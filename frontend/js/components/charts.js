// Thin wrapper around Chart.js so pages can re-render a chart on the same
// canvas every time they reload without Chart.js throwing a "canvas already
// in use" error.
const ChartRegistry = {};

const CHART_PALETTE = ["#2563eb", "#16a34a", "#d97706", "#dc2626", "#7c3aed", "#0891b2", "#db2777", "#4b5563"];

function renderChart(canvasId, config) {
    const canvas = document.getElementById(canvasId);
    if (!canvas) return null;
    if (ChartRegistry[canvasId]) {
        ChartRegistry[canvasId].destroy();
    }
    const chart = new Chart(canvas, config);
    ChartRegistry[canvasId] = chart;
    return chart;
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
