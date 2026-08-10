const PAGE_LIST = ["dashboard", "students", "attendance", "admissions", "rankings", "search", "courses", "duty"];

const PAGE_LOADERS = {
    dashboard: loadDashboard,
    students: loadStudents,
    attendance: loadAttendanceStudentOptions,
    admissions: loadAdmissions,
    rankings: loadRankings,
    search: function () {},
    courses: loadCourseOptions,
    duty: function () {}
};

function switchPage(page) {
    const loader = PAGE_LOADERS[page];
    if (loader) loader();
}

document.addEventListener("DOMContentLoaded", function () {
    initNavbar(PAGE_LIST, switchPage);
    loadDashboard();

    document.getElementById("student-form").addEventListener("submit", submitNewStudent);
    document.getElementById("undo-btn").addEventListener("click", runUndo);
    document.getElementById("attendance-form").addEventListener("submit", submitAttendance);
    document.getElementById("attendance-student-select").addEventListener("change", fetchAttendanceHistory);
    document.getElementById("admission-form").addEventListener("submit", submitAdmission);
    document.getElementById("process-admission-btn").addEventListener("click", processNextAdmission);
    document.getElementById("rankings-limit").addEventListener("input", loadRankings);
    document.getElementById("search-prefix").addEventListener("input", onSearchInput);
    document.getElementById("course-select").addEventListener("change", fetchPrereqChain);
    document.getElementById("prereq-form").addEventListener("submit", submitPrereq);
    document.getElementById("duty-form").addEventListener("submit", submitDuty);
    document.getElementById("duty-next-btn").addEventListener("click", assignNextDuty);

    document.getElementById("logout-btn").addEventListener("click", function () {
        signOutUser().then(function () {
            window.location.href = "index.html";
        });
    });

    watchAuthState(
        function (user) {
            document.getElementById("nav-user-email").textContent = user.displayName || user.email;
        },
        function () {
            window.location.href = "index.html";
        }
    );
});
