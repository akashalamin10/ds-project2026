function initNavbar(pages, onSwitch) {
    const buttons = document.querySelectorAll(".nav-links button");
    buttons.forEach(function (btn) {
        btn.addEventListener("click", function () {
            buttons.forEach(function (b) { b.classList.remove("active"); });
            btn.classList.add("active");
            const target = btn.getAttribute("data-page");
            pages.forEach(function (p) {
                document.getElementById("page-" + p).classList.remove("active");
            });
            document.getElementById("page-" + target).classList.add("active");
            onSwitch(target);
        });
    });
}
