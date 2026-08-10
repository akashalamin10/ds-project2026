async function submitDuty(event) {
    event.preventDefault();
    const name = document.getElementById("duty-name").value;
    try {
        await api.addDuty({ name: name });
        showToast("ADDED TO ROTATION :: " + name);
        document.getElementById("duty-form").reset();
    } catch (err) {
        showToast(err.message, true);
    }
}

async function assignNextDuty() {
    const display = document.getElementById("duty-current");
    try {
        const result = await api.nextDuty();
        display.textContent = result.assigned;
        display.classList.remove("glitch-text");
        void display.offsetWidth;
        display.classList.add("glitch-text");
    } catch (err) {
        showToast(err.message, true);
    }
}
