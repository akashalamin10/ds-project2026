async function loadRankings() {
    const tbody = document.getElementById("rankings-tbody");
    const limitInput = document.getElementById("rankings-limit");
    tbody.innerHTML = '<tr><td colspan="3"><div class="loader"></div></td></tr>';
    try {
        const limit = limitInput.value ? parseInt(limitInput.value, 10) : 0;
        const ranked = await api.rankings(limit);
        if (!ranked.length) {
            tbody.innerHTML = '<tr><td colspan="3"><div class="empty-state">No records to rank</div></td></tr>';
            renderRankingsChart([]);
            return;
        }
        tbody.innerHTML = ranked.map(function (s, idx) {
            return '<tr>' +
                '<td><span class="badge" style="' + (idx === 0 ? 'background:var(--amber-tint);color:var(--amber)' : '') + '">#' + (idx + 1) + '</span></td>' +
                '<td>' + s.name + '</td>' +
                '<td>' + s.gpa.toFixed(2) + '</td>' +
                '</tr>';
        }).join("");
        renderRankingsChart(ranked);
    } catch (err) {
        tbody.innerHTML = '<tr><td colspan="3"><div class="empty-state">' + err.message + '</div></td></tr>';
        showChartError("chart-rankings", "chart-rankings-empty", "Could not load data — " + err.message);
    }
}

function renderRankingsChart(ranked) {
    const top = ranked.slice(0, 10);
    const empty = document.getElementById("chart-rankings-empty");
    const canvas = document.getElementById("chart-rankings");
    if (!top.length) {
        empty.classList.remove("hidden");
        canvas.classList.add("hidden");
        return;
    }
    empty.classList.add("hidden");
    canvas.classList.remove("hidden");

    renderChart("chart-rankings", {
        type: "bar",
        data: {
            labels: top.map(function (s) { return s.name; }),
            datasets: [{
                label: "GPA",
                data: top.map(function (s) { return s.gpa; }),
                backgroundColor: "#d97706",
                borderRadius: 6,
                maxBarThickness: 26
            }]
        },
        options: Object.assign({}, CHART_BASE_OPTIONS, {
            indexAxis: "y",
            plugins: Object.assign({}, CHART_BASE_OPTIONS.plugins, { legend: { display: false } }),
            scales: {
                x: gridScale({ beginAtZero: true, suggestedMax: 4.0 }),
                y: gridScale({ grid: { display: false } })
            }
        })
    });
}
