function downloadBlob(content, filename, mimeType) {
    const blob = new Blob([content], { type: mimeType });
    const url = URL.createObjectURL(blob);
    const link = document.createElement("a");
    link.href = url;
    link.download = filename;
    document.body.appendChild(link);
    link.click();
    document.body.removeChild(link);
    URL.revokeObjectURL(url);
}

function timestampSlug() {
    return new Date().toISOString().replace(/[:.]/g, "-");
}

function toCSV(rows, columns) {
    const escape = function (val) {
        const str = val === null || val === undefined ? "" : String(val);
        if (/[",\n]/.test(str)) return '"' + str.replace(/"/g, '""') + '"';
        return str;
    };
    const header = columns.map(function (c) { return escape(c.label); }).join(",");
    const body = rows.map(function (row) {
        return columns.map(function (c) { return escape(row[c.key]); }).join(",");
    }).join("\n");
    return header + "\n" + body;
}

// Pulls every collection the API exposes and bundles it into one downloadable
// JSON file. This is a full snapshot of what the backend currently holds
// in memory (and in Firestore, for students, if that's configured) — not a
// live database file, since the C backend has no built-in export endpoint.
async function exportFullDatabase() {
    const btn = document.getElementById("export-db-btn");
    if (btn) { btn.disabled = true; btn.textContent = "Exporting..."; }
    try {
        const [students, admissions, courses, rankings] = await Promise.all([
            api.listStudents(),
            api.listAdmissions(),
            api.listCourses(),
            api.rankings()
        ]);

        const attendance = {};
        for (const s of students) {
            try {
                attendance[s.id] = await api.listAttendance(s.id);
            } catch (e) {
                attendance[s.id] = [];
            }
        }

        const snapshot = {
            exported_at: new Date().toISOString(),
            students: students,
            admissions_queue: admissions,
            courses: courses,
            rankings: rankings,
            attendance_by_student_id: attendance
        };

        downloadBlob(
            JSON.stringify(snapshot, null, 2),
            "sms-database-export-" + timestampSlug() + ".json",
            "application/json"
        );
        showToast("Database export downloaded");
    } catch (err) {
        showToast("Export failed: " + err.message, true);
    } finally {
        if (btn) { btn.disabled = false; btn.textContent = "Export Database"; }
    }
}

async function exportStudentsCSV() {
    try {
        const students = await api.listStudents();
        if (!students.length) {
            showToast("No student records to export", true);
            return;
        }
        const csv = toCSV(students, [
            { key: "id", label: "ID" },
            { key: "roll_no", label: "Roll Number" },
            { key: "name", label: "Name" },
            { key: "department", label: "Department" },
            { key: "gpa", label: "GPA" }
        ]);
        downloadBlob(csv, "students-" + timestampSlug() + ".csv", "text/csv");
        showToast("Students CSV downloaded");
    } catch (err) {
        showToast("Export failed: " + err.message, true);
    }
}
