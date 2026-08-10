async function loadStudents() {
    const tbody = document.getElementById("students-tbody");
    tbody.innerHTML = '<tr><td colspan="6"><div class="loader"></div></td></tr>';
    try {
        const students = await api.listStudents();
        if (!students.length) {
            tbody.innerHTML = '<tr><td colspan="6"><div class="empty-state">NO RECORDS :: BST IS EMPTY</div></td></tr>';
            return;
        }
        tbody.innerHTML = students.map(function (s) {
            return '<tr>' +
                '<td>' + s.id + '</td>' +
                '<td>' + s.roll_no + '</td>' +
                '<td>' + s.name + '</td>' +
                '<td>' + s.department + '</td>' +
                '<td>' + s.gpa.toFixed(2) + '</td>' +
                '<td><button class="btn magenta small" onclick="deleteStudentRow(' + s.id + ')">DELETE</button></td>' +
                '</tr>';
        }).join("");
    } catch (err) {
        tbody.innerHTML = '<tr><td colspan="6"><div class="empty-state">' + err.message + '</div></td></tr>';
    }
}

async function deleteStudentRow(id) {
    try {
        await api.deleteStudent(id);
        showToast("Record deleted :: ID " + id);
        loadStudents();
        loadDashboard();
    } catch (err) {
        showToast(err.message, true);
    }
}

async function submitNewStudent(event) {
    event.preventDefault();
    const roll = document.getElementById("student-roll").value;
    const name = document.getElementById("student-name").value;
    const dept = document.getElementById("student-dept").value;
    const gpa = document.getElementById("student-gpa").value;
    try {
        await api.createStudent({
            roll_no: parseInt(roll, 10),
            name: name,
            department: dept,
            gpa: parseFloat(gpa)
        });
        showToast("Record inserted :: " + name);
        document.getElementById("student-form").reset();
        loadStudents();
        loadDashboard();
    } catch (err) {
        showToast(err.message, true);
    }
}

async function runUndo() {
    try {
        const result = await api.undo();
        showToast(result.message.toUpperCase());
        loadStudents();
        loadDashboard();
    } catch (err) {
        showToast(err.message, true);
    }
}
