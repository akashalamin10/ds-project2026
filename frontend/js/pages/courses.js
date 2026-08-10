async function loadCourseOptions() {
    const select = document.getElementById("course-select");
    try {
        const courses = await api.listCourses();
        select.innerHTML = courses.map(function (c) {
            return '<option value="' + c.id + '">' + c.name + '</option>';
        }).join("");
        if (courses.length) fetchPrereqChain();
    } catch (err) {
        showToast(err.message, true);
    }
}

async function fetchPrereqChain() {
    const select = document.getElementById("course-select");
    const container = document.getElementById("prereq-chain");
    if (!select.value) return;
    container.innerHTML = '<div class="loader"></div>';
    try {
        const chain = await api.prereqChain(select.value);
        if (!chain.length) {
            container.innerHTML = '<div class="empty-state">NO PREREQUISITES LINKED</div>';
            return;
        }
        container.innerHTML = chain.map(function (c) {
            return '<span class="badge" style="color:var(--mint);margin:4px;">' + c.name + '</span>';
        }).join("");
    } catch (err) {
        container.innerHTML = '<div class="empty-state">' + err.message + '</div>';
    }
}

async function submitPrereq(event) {
    event.preventDefault();
    const courseId = document.getElementById("prereq-course-id").value;
    const prereqId = document.getElementById("prereq-target-id").value;
    try {
        await api.addPrereq({ course_id: parseInt(courseId, 10), prereq_id: parseInt(prereqId, 10) });
        showToast("PREREQUISITE EDGE ADDED");
        document.getElementById("prereq-form").reset();
        fetchPrereqChain();
    } catch (err) {
        showToast(err.message, true);
    }
}
