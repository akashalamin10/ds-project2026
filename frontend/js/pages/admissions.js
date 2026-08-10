async function loadAdmissions() {
    const tbody = document.getElementById("admissions-tbody");
    tbody.innerHTML = '<tr><td colspan="4"><div class="loader"></div></td></tr>';
    try {
        const list = await api.listAdmissions();
        if (!list.length) {
            tbody.innerHTML = '<tr><td colspan="4"><div class="empty-state">Queue is empty</div></td></tr>';
            renderAdmissionsChart([]);
            return;
        }
        tbody.innerHTML = list.map(function (a, idx) {
            return '<tr>' +
                '<td>' + (idx === 0 ? '<span class="badge" style="background:var(--mint-tint);color:var(--mint)">FRONT</span>' : idx + 1) + '</td>' +
                '<td>' + a.name + '</td>' +
                '<td>' + a.department + '</td>' +
                '<td>' + a.gpa.toFixed(2) + '</td>' +
                '</tr>';
        }).join("");
        renderAdmissionsChart(list);
    } catch (err) {
        tbody.innerHTML = '<tr><td colspan="4"><div class="empty-state">' + err.message + '</div></td></tr>';
        showChartError("chart-admissions", "chart-admissions-empty", "Could not load data — " + err.message);
    }
}

function renderAdmissionsChart(list) {
    const empty = document.getElementById("chart-admissions-empty");
    const canvas = document.getElementById("chart-admissions");
    if (!list.length) {
        empty.classList.remove("hidden");
        canvas.classList.add("hidden");
        return;
    }
    empty.classList.add("hidden");
    canvas.classList.remove("hidden");

    const counts = {};
    list.forEach(function (a) {
        const dept = a.department || "Unassigned";
        counts[dept] = (counts[dept] || 0) + 1;
    });
    const labels = Object.keys(counts);

    renderChart("chart-admissions", {
        type: "doughnut",
        data: {
            labels: labels,
            datasets: [{
                data: labels.map(function (l) { return counts[l]; }),
                backgroundColor: CHART_PALETTE,
                borderWidth: 2,
                borderColor: "#ffffff"
            }]
        },
        options: Object.assign({}, CHART_BASE_OPTIONS, {
            cutout: "62%",
            plugins: Object.assign({}, CHART_BASE_OPTIONS.plugins, {
                legend: { position: "bottom", labels: { font: { family: "Inter", size: 11 }, color: "#64748b", boxWidth: 10, padding: 12 } }
            })
        })
    });
}

async function submitAdmission(event) {
    event.preventDefault();
    const name = document.getElementById("admission-name").value;
    const dept = document.getElementById("admission-dept").value;
    const gpa = document.getElementById("admission-gpa").value;
    try {
        await api.createAdmission({ name: name, department: dept, gpa: parseFloat(gpa) });
        showToast("Applicant enqueued :: " + name);
        document.getElementById("admission-form").reset();
        loadAdmissions();
    } catch (err) {
        showToast(err.message, true);
    }
}

async function processNextAdmission() {
    try {
        const result = await api.processAdmission();
        showToast("Admitted :: " + result.name + " -> Roll " + result.roll_no);
        loadAdmissions();
        loadDashboard();
    } catch (err) {
        showToast(err.message, true);
    }
}
