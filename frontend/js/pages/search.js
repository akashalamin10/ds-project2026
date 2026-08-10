let searchDebounce = null;

function onSearchInput() {
    clearTimeout(searchDebounce);
    searchDebounce = setTimeout(runSearch, 250);
}

async function runSearch() {
    const input = document.getElementById("search-prefix");
    const results = document.getElementById("search-results");
    const prefix = input.value.trim();
    if (!prefix) {
        results.innerHTML = '<div class="empty-state">TYPE A NAME PREFIX TO SEARCH THE TRIE</div>';
        return;
    }
    results.innerHTML = '<div class="loader"></div>';
    try {
        const matches = await api.search(prefix);
        if (!matches.length) {
            results.innerHTML = '<div class="empty-state">NO MATCHES FOUND</div>';
            return;
        }
        results.innerHTML = matches.map(function (s) {
            return '<div class="panel fade-up" style="margin-bottom:10px;">' +
                '<div class="tag">ID ' + s.id + ' :: ROLL ' + s.roll_no + '</div>' +
                '<div class="panel-title" style="margin-top:6px;">' + s.name + '</div>' +
                '<div style="color:var(--text-dim);font-size:0.85rem;">' + s.department + ' :: GPA ' + s.gpa.toFixed(2) + '</div>' +
                '</div>';
        }).join("");
    } catch (err) {
        results.innerHTML = '<div class="empty-state">' + err.message + '</div>';
    }
}
