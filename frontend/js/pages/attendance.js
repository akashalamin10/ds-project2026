async function loadAttendanceStudentOptions() {
    const select = document.getElementById("attendance-student-select");
    try {
        const students = await api.listStudents();
        select.innerHTML = students.map(function (s) {
            return '<option value="' + s.id + '">' + s.name + ' (ID ' + s.id + ')</option>';
        }).join("");
        if (students.length) fetchAttendanceHistory();
        else renderAttendanceChart([]);
    } catch (err) {
        showToast(err.message, true);
        showChartError("chart-attendance", "chart-attendance-empty", "Could not load data — " + err.message);
    }
}

async function fetchAttendanceHistory() {
    const select = document.getElementById("attendance-student-select");
    const tbody = document.getElementById("attendance-tbody");
    if (!select.value) return;
    tbody.innerHTML = '<tr><td colspan="2"><div class="loader"></div></td></tr>';
    try {
        const records = await api.listAttendance(select.value);
        if (!records.length) {
            tbody.innerHTML = '<tr><td colspan="2"><div class="empty-state">No attendance logged</div></td></tr>';
            renderAttendanceChart([]);
            return;
        }
        tbody.innerHTML = records.map(function (r) {
            return '<tr>' +
                '<td>' + r.date + '</td>' +
                '<td><span class="badge" style="' + (r.present ? 'background:var(--mint-tint);color:var(--mint)' : 'background:var(--magenta-tint);color:var(--magenta)') + '">' +
                (r.present ? 'PRESENT' : 'ABSENT') + '</span></td>' +
                '</tr>';
        }).join("");
        renderAttendanceChart(records);
    } catch (err) {
        tbody.innerHTML = '<tr><td colspan="2"><div class="empty-state">' + err.message + '</div></td></tr>';
        showChartError("chart-attendance", "chart-attendance-empty", "Could not load data — " + err.message);
    }
}

function renderAttendanceChart(records) {
    const empty = document.getElementById("chart-attendance-empty");
    const canvas = document.getElementById("chart-attendance");
    if (!records.length) {
        empty.classList.remove("hidden");
        canvas.classList.add("hidden");
        return;
    }
    empty.classList.add("hidden");
    canvas.classList.remove("hidden");

    const present = records.filter(function (r) { return r.present; }).length;
    const absent = records.length - present;

    renderChart("chart-attendance", {
        type: "doughnut",
        data: {
            labels: ["Present", "Absent"],
            datasets: [{
                data: [present, absent],
                backgroundColor: ["#16a34a", "#dc2626"],
                borderWidth: 2,
                borderColor: "#ffffff"
            }]
        },
        options: Object.assign({}, CHART_BASE_OPTIONS, {
            cutout: "68%",
            plugins: Object.assign({}, CHART_BASE_OPTIONS.plugins, {
                legend: { position: "bottom", labels: { font: { family: "Inter", size: 11 }, color: "#64748b", boxWidth: 10, padding: 12 } }
            })
        })
    });
}

async function submitAttendance(event) {
    event.preventDefault();
    const select = document.getElementById("attendance-student-select");
    const date = document.getElementById("attendance-date").value;
    const present = document.getElementById("attendance-present").value === "true";
    if (!select.value) {
        showToast("Select a student first", true);
        return;
    }
    try {
        await api.addAttendance(select.value, { date: date, present: present });
        showToast("Attendance logged :: " + date);
        fetchAttendanceHistory();
    } catch (err) {
        showToast(err.message, true);
    }
}
