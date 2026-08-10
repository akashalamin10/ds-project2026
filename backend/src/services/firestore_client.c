#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include "firestore_client.h"
#include "../../vendor/cJSON.h"

#define BASE_URL_FMT "https://firestore.googleapis.com/v1/projects/%s/databases/(default)/documents/students"
#define URL_BUFFER_SIZE 512

static char g_project_id[128] = "";
static int g_enabled = 0;

typedef struct {
    char* data;
    size_t size;
} MemBuffer;

static size_t write_callback(void* contents, size_t size, size_t nmemb, void* userp) {
    size_t real_size = size * nmemb;
    MemBuffer* mem = (MemBuffer*)userp;
    char* ptr = (char*)realloc(mem->data, mem->size + real_size + 1);
    if (!ptr) return 0;
    mem->data = ptr;
    memcpy(&(mem->data[mem->size]), contents, real_size);
    mem->size += real_size;
    mem->data[mem->size] = 0;
    return real_size;
}

void firestore_init(const char* project_id) {
    if (!project_id || project_id[0] == '\0') {
        g_enabled = 0;
        return;
    }
    strncpy(g_project_id, project_id, sizeof(g_project_id) - 1);
    g_project_id[sizeof(g_project_id) - 1] = '\0';
    g_enabled = 1;
    curl_global_init(CURL_GLOBAL_DEFAULT);
}

int firestore_is_enabled(void) {
    return g_enabled;
}

static CURL* new_request(const char* url, MemBuffer* buf) {
    CURL* curl = curl_easy_init();
    buf->data = (char*)malloc(1);
    buf->data[0] = '\0';
    buf->size = 0;
    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void*)buf);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 8L);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 1L);
    return curl;
}

static cJSON* build_fields_object(const Student* s) {
    cJSON* fields = cJSON_CreateObject();

    cJSON* roll = cJSON_CreateObject();
    char roll_str[16];
    snprintf(roll_str, sizeof(roll_str), "%d", s->roll_no);
    cJSON_AddStringToObject(roll, "integerValue", roll_str);
    cJSON_AddItemToObject(fields, "roll_no", roll);

    cJSON* name = cJSON_CreateObject();
    cJSON_AddStringToObject(name, "stringValue", s->name);
    cJSON_AddItemToObject(fields, "name", name);

    cJSON* dept = cJSON_CreateObject();
    cJSON_AddStringToObject(dept, "stringValue", s->department);
    cJSON_AddItemToObject(fields, "department", dept);

    cJSON* gpa = cJSON_CreateObject();
    cJSON_AddNumberToObject(gpa, "doubleValue", s->gpa);
    cJSON_AddItemToObject(fields, "gpa", gpa);

    cJSON* present = cJSON_CreateObject();
    char present_str[16];
    snprintf(present_str, sizeof(present_str), "%d", s->attendance_present);
    cJSON_AddStringToObject(present, "integerValue", present_str);
    cJSON_AddItemToObject(fields, "attendance_present", present);

    cJSON* total = cJSON_CreateObject();
    char total_str[16];
    snprintf(total_str, sizeof(total_str), "%d", s->attendance_total);
    cJSON_AddStringToObject(total, "integerValue", total_str);
    cJSON_AddItemToObject(fields, "attendance_total", total);

    cJSON* root = cJSON_CreateObject();
    cJSON_AddItemToObject(root, "fields", fields);
    return root;
}

int firestore_upsert_student(const Student* s) {
    if (!g_enabled) return 0;

    char url[URL_BUFFER_SIZE];
    snprintf(url, sizeof(url), BASE_URL_FMT "/%d", g_project_id, s->id);

    MemBuffer buf;
    CURL* curl = new_request(url, &buf);
    if (!curl) {
        free(buf.data);
        return 0;
    }

    cJSON* body = build_fields_object(s);
    char* body_str = cJSON_PrintUnformatted(body);

    struct curl_slist* headers = NULL;
    headers = curl_slist_append(headers, "Content-Type: application/json");

    curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "PATCH");
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, body_str);
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);

    CURLcode res = curl_easy_perform(curl);
    long http_code = 0;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);

    int success = (res == CURLE_OK && http_code >= 200 && http_code < 300);
    if (!success) {
        fprintf(stderr, "firestore_upsert_student failed: curl=%d http=%ld body=%s\n",
                res, http_code, buf.data ? buf.data : "");
    }

    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);
    free(body_str);
    cJSON_Delete(body);
    free(buf.data);
    return success;
}

int firestore_delete_student(int id) {
    if (!g_enabled) return 0;

    char url[URL_BUFFER_SIZE];
    snprintf(url, sizeof(url), BASE_URL_FMT "/%d", g_project_id, id);

    MemBuffer buf;
    CURL* curl = new_request(url, &buf);
    if (!curl) {
        free(buf.data);
        return 0;
    }

    curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "DELETE");

    CURLcode res = curl_easy_perform(curl);
    long http_code = 0;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);

    int success = (res == CURLE_OK && http_code >= 200 && http_code < 300);

    curl_easy_cleanup(curl);
    free(buf.data);
    return success;
}

static int extract_id_from_name(const char* name_field) {
    const char* last_slash = strrchr(name_field, '/');
    if (!last_slash) return -1;
    return atoi(last_slash + 1);
}

int firestore_list_students(Student*** out_array, int* out_count) {
    *out_array = NULL;
    *out_count = 0;
    if (!g_enabled) return 0;

    char url[URL_BUFFER_SIZE];
    snprintf(url, sizeof(url), BASE_URL_FMT "?pageSize=300", g_project_id);

    MemBuffer buf;
    CURL* curl = new_request(url, &buf);
    if (!curl) {
        free(buf.data);
        return 0;
    }

    CURLcode res = curl_easy_perform(curl);
    long http_code = 0;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);
    curl_easy_cleanup(curl);

    if (res != CURLE_OK || http_code < 200 || http_code >= 300) {
        fprintf(stderr, "firestore_list_students failed: curl=%d http=%ld\n", res, http_code);
        free(buf.data);
        return 0;
    }

    cJSON* root = cJSON_Parse(buf.data);
    free(buf.data);
    if (!root) return 0;

    cJSON* documents = cJSON_GetObjectItem(root, "documents");
    if (!cJSON_IsArray(documents)) {
        cJSON_Delete(root);
        return 1;
    }

    int count = cJSON_GetArraySize(documents);
    Student** arr = (Student**)malloc(sizeof(Student*) * (count > 0 ? count : 1));
    int written = 0;

    for (int i = 0; i < count; i++) {
        cJSON* doc = cJSON_GetArrayItem(documents, i);
        cJSON* name_field = cJSON_GetObjectItem(doc, "name");
        cJSON* fields = cJSON_GetObjectItem(doc, "fields");
        if (!cJSON_IsString(name_field) || !fields) continue;

        int id = extract_id_from_name(name_field->valuestring);
        if (id < 0) continue;

        cJSON* roll = cJSON_GetObjectItem(fields, "roll_no");
        cJSON* nm = cJSON_GetObjectItem(fields, "name");
        cJSON* dept = cJSON_GetObjectItem(fields, "department");
        cJSON* gpa = cJSON_GetObjectItem(fields, "gpa");
        cJSON* present = cJSON_GetObjectItem(fields, "attendance_present");
        cJSON* total = cJSON_GetObjectItem(fields, "attendance_total");

        int roll_no = roll ? atoi(cJSON_GetObjectItem(roll, "integerValue")->valuestring) : 0;
        const char* name_val = nm ? cJSON_GetObjectItem(nm, "stringValue")->valuestring : "Unknown";
        const char* dept_val = dept ? cJSON_GetObjectItem(dept, "stringValue")->valuestring : "General";
        double gpa_val = gpa ? cJSON_GetObjectItem(gpa, "doubleValue")->valuedouble : 0.0;

        Student* s = student_create(id, roll_no, name_val, dept_val, gpa_val);
        if (present) s->attendance_present = atoi(cJSON_GetObjectItem(present, "integerValue")->valuestring);
        if (total) s->attendance_total = atoi(cJSON_GetObjectItem(total, "integerValue")->valuestring);

        arr[written++] = s;
    }

    cJSON_Delete(root);
    *out_array = arr;
    *out_count = written;
    return 1;
}
