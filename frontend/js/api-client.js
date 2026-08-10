const API_BASE_URL = window.SMS_API_BASE_URL || "http://localhost:8080";

async function apiRequest(method, path, body) {
    const options = {
        method: method,
        headers: { "Content-Type": "application/json" }
    };
    if (body !== undefined) options.body = JSON.stringify(body);
    const res = await fetch(API_BASE_URL + path, options);
    let data = null;
    try {
        data = await res.json();
    } catch (e) {
        data = null;
    }
    if (!res.ok) {
        const message = data && data.error ? data.error : "request failed";
        throw new Error(message);
    }
    return data;
}

const api = {
    listStudents: () => apiRequest("GET", "/api/students"),
    getStudent: (id) => apiRequest("GET", "/api/students/" + id),
    createStudent: (payload) => apiRequest("POST", "/api/students", payload),
    deleteStudent: (id) => apiRequest("DELETE", "/api/students/" + id),
    undo: () => apiRequest("POST", "/api/undo"),
    listAttendance: (id) => apiRequest("GET", "/api/attendance/" + id),
    addAttendance: (id, payload) => apiRequest("POST", "/api/attendance/" + id, payload),
    listAdmissions: () => apiRequest("GET", "/api/admissions"),
    createAdmission: (payload) => apiRequest("POST", "/api/admissions", payload),
    processAdmission: () => apiRequest("POST", "/api/admissions/process"),
    rankings: (limit) => apiRequest("GET", "/api/rankings" + (limit ? "?limit=" + limit : "")),
    search: (prefix) => apiRequest("GET", "/api/search?prefix=" + encodeURIComponent(prefix)),
    addDuty: (payload) => apiRequest("POST", "/api/duty", payload),
    nextDuty: () => apiRequest("GET", "/api/duty/next"),
    listCourses: () => apiRequest("GET", "/api/courses"),
    addPrereq: (payload) => apiRequest("POST", "/api/courses/prereq", payload),
    prereqChain: (id) => apiRequest("GET", "/api/courses/" + id + "/prereqs"),
    health: () => apiRequest("GET", "/health")
};
