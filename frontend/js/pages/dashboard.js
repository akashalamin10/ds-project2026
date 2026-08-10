async function loadDashboard() {
    const grid = document.getElementById("dashboard-stats");
    const modules = document.getElementById("dashboard-modules");
    grid.innerHTML = '<div class="loader"></div>';
    try {
        const [students, admissions, courses] = await Promise.all([
            api.listStudents(),
            api.listAdmissions(),
            api.listCourses()
        ]);
        const avgGpa = students.length
            ? (students.reduce(function (sum, s) { return sum + s.gpa; }, 0) / students.length).toFixed(2)
            : "0.00";
        grid.innerHTML = [
            statCard("TOTAL RECORDS", students.length, ""),
            statCard("PENDING ADMISSIONS", admissions.length, "amber"),
            statCard("ACTIVE COURSES", courses.length, "mint"),
            statCard("AVG GPA", avgGpa, "magenta")
        ].join("");

        renderDepartmentChart(students);
        renderGpaDistributionChart(students);

        modules.innerHTML = [
            moduleCard("BST", "STUDENT RECORDS", "Ordered by roll number for fast range access.", ""),
            moduleCard("HASH TABLE", "ID LOOKUP", "O(1) direct lookup by student identifier.", "mint"),
            moduleCard("LINKED LIST", "ENROLLMENT LOG", "Tracks the live order students joined.", ""),
            moduleCard("DOUBLY LIST", "ATTENDANCE HISTORY", "Forward and backward traversal by date.", "amber"),
            moduleCard("STACK", "UNDO ENGINE", "Reverses the most recent add or delete.", "magenta"),
            moduleCard("QUEUE", "ADMISSIONS", "First-in first-out processing of applicants.", "amber"),
            moduleCard("CIRCULAR QUEUE", "DUTY ROTATION", "Round-robin invigilation assignment.", "mint"),
            moduleCard("MAX HEAP", "MERIT RANKING", "Extracts top GPA performers on demand.", "magenta"),
            moduleCard("TRIE", "NAME SEARCH", "Prefix-based autocomplete lookup.", ""),
            moduleCard("GRAPH + BFS", "PREREQUISITES", "Maps course dependency chains.", "mint")
        ].join("");
    } catch (err) {
        grid.innerHTML = '<div class="empty-state">Could not load dashboard — ' + err.message + '</div>';
        showChartError("chart-department", "chart-department-empty", "Could not load data — " + err.message);
        showChartError("chart-gpa", "chart-gpa-empty", "Could not load data — " + err.message);
    }
}

function renderDepartmentChart(students) {
    const counts = {};
    students.forEach(function (s) {
        const dept = s.department || "Unassigned";
        counts[dept] = (counts[dept] || 0) + 1;
    });
    const labels = Object.keys(counts);
    const data = labels.map(function (l) { return counts[l]; });

    if (!labels.length) {
        document.getElementById("chart-department-empty").classList.remove("hidden");
        document.getElementById("chart-department").classList.add("hidden");
        return;
    }
    document.getElementById("chart-department-empty").classList.add("hidden");
    document.getElementById("chart-department").classList.remove("hidden");

    renderChart("chart-department", {
        type: "bar",
        data: {
            labels: labels,
            datasets: [{
                label: "Students",
                data: data,
                backgroundColor: "#2563eb",
                borderRadius: 6,
                maxBarThickness: 42
            }]
        },
        options: Object.assign({}, CHART_BASE_OPTIONS, {
            plugins: Object.assign({}, CHART_BASE_OPTIONS.plugins, { legend: { display: false } }),
            scales: {
                x: gridScale({ grid: { display: false } }),
                y: gridScale({ beginAtZero: true, ticks: { precision: 0 } })
            }
        })
    });
}

function renderGpaDistributionChart(students) {
    const buckets = [
        { label: "0.0 – 2.0", min: 0, max: 2.0, count: 0 },
        { label: "2.0 – 2.5", min: 2.0, max: 2.5, count: 0 },
        { label: "2.5 – 3.0", min: 2.5, max: 3.0, count: 0 },
        { label: "3.0 – 3.5", min: 3.0, max: 3.5, count: 0 },
        { label: "3.5 – 4.0", min: 3.5, max: 4.01, count: 0 }
    ];
    students.forEach(function (s) {
        const bucket = buckets.find(function (b) { return s.gpa >= b.min && s.gpa < b.max; });
        if (bucket) bucket.count += 1;
    });

    if (!students.length) {
        document.getElementById("chart-gpa-empty").classList.remove("hidden");
        document.getElementById("chart-gpa").classList.add("hidden");
        return;
    }
    document.getElementById("chart-gpa-empty").classList.add("hidden");
    document.getElementById("chart-gpa").classList.remove("hidden");

    renderChart("chart-gpa", {
        type: "bar",
        data: {
            labels: buckets.map(function (b) { return b.label; }),
            datasets: [{
                label: "Students",
                data: buckets.map(function (b) { return b.count; }),
                backgroundColor: "#16a34a",
                borderRadius: 6,
                maxBarThickness: 42
            }]
        },
        options: Object.assign({}, CHART_BASE_OPTIONS, {
            plugins: Object.assign({}, CHART_BASE_OPTIONS.plugins, { legend: { display: false } }),
            scales: {
                x: gridScale({ grid: { display: false } }),
                y: gridScale({ beginAtZero: true, ticks: { precision: 0 } })
            }
        })
    });
}

function statCard(label, value, color) {
    return '<div class="stat-card fade-up ' + color + '">' +
        '<div class="stat-label">' + label + '</div>' +
        '<div class="stat-value">' + value + '</div>' +
        '</div>';
}

function moduleCard(tag, title, desc, color) {
    return '<div class="panel fade-up">' +
        '<div class="tag ' + colorClass(color) + '">' + tag + '</div>' +
        '<div class="panel-title" style="margin-top:10px;">' + title + '</div>' +
        '<div style="color:var(--text-dim);font-size:0.86rem;margin-top:6px;">' + desc + '</div>' +
        '</div>';
}

function colorClass(color) {
    if (color === "magenta") return "magenta";
    if (color === "amber") return "amber";
    if (color === "mint") return "mint";
    return "";
}
