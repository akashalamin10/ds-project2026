// Thin wrapper around Chart.js so pages can re-render a chart on the same
// canvas every time they reload without Chart.js throwing a "canvas already
// in use" error.
const ChartRegistry = {};

const CHART_PALETTE = ["#2563eb", "#16a34a", "#d97706", "#dc2626", "#7c3aed", "#0891b2", "#db2777", "#4b5563"];

function chartLibraryMissing(canvasId) {
    const canvas = document.getElementById(canvasId);
    if (!canvas) return;
    const wrap = canvas.parentElement;
    let notice = wrap.querySelector(".chart-load-error");
    if (!notice) {
        notice = document.createElement("div");
        notice.className = "empty-state chart-load-error";
        wrap.appendChild(notice);
    }
    notice.textContent = "Charting library failed to load — check your internet connection and refresh.";
    canvas.classList.add("hidden");
    console.error("Chart.js is not loaded; cannot render #" + canvasId);
}

// Used by page loaders when the underlying API call itself failed, so the
// chart area shows a real reason instead of staying blank.
function showChartError(canvasId, emptyId, message) {
    const canvas = document.getElementById(canvasId);
    const empty = document.getElementById(emptyId);
    if (canvas) canvas.classList.add("hidden");
    if (empty) {
        empty.textContent = message || "Could not load chart data";
        empty.classList.remove("hidden");
    }
}

function renderChart(canvasId, config) {
    const canvas = document.getElementById(canvasId);
    if (!canvas) return null;
    if (typeof Chart === "undefined") {
        chartLibraryMissing(canvasId);
        return null;
    }
    try {
        if (ChartRegistry[canvasId]) {
            ChartRegistry[canvasId].destroy();
        }
        const chart = new Chart(canvas, config);
        ChartRegistry[canvasId] = chart;
        return chart;
    } catch (err) {
        console.error("Failed to render chart #" + canvasId, err);
        return null;
    }
}

const CHART_BASE_OPTIONS = {
    responsive: true,
    maintainAspectRatio: false,
    plugins: {
        legend: { labels: { font: { family: "Inter", size: 11 }, color: "#64748b" } },
        tooltip: {
            backgroundColor: "#0f172a",
            titleFont: { family: "Inter", weight: "600" },
            bodyFont: { family: "Inter" },
            padding: 10,
            cornerRadius: 8
        }
    }
};

function gridScale(extra) {
    return Object.assign({
        grid: { color: "#eef2f7" },
        ticks: { font: { family: "Inter", size: 11 }, color: "#64748b" }
    }, extra || {});
}
