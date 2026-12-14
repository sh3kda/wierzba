'use strict';

(() => {
    const toggleButton = document.getElementById('theme-toggle');
    const themeStatus = document.getElementById('theme-status');

    function updateThemeLabel() {
        if (!toggleButton) return;
        const isDark = document.body.classList.contains('dark-theme');
        toggleButton.setAttribute('aria-label', isDark ? 'Włącz jasny motyw' : 'Włącz ciemny motyw');
    }

    try {
        if (localStorage.getItem('theme') === 'light') document.body.classList.remove('dark-theme');
        if (localStorage.getItem('theme') === 'dark') document.body.classList.add('dark-theme');
    } catch (error) {
        if (!(error instanceof DOMException) || !['SecurityError', 'QuotaExceededError'].includes(error.name)) throw error;
        if (themeStatus) {
            themeStatus.textContent = 'Pamięć przeglądarki jest niedostępna. Motyw zmieni się tylko na tej stronie.';
            themeStatus.hidden = false;
        }
    }
    updateThemeLabel();

    if (toggleButton) {
        toggleButton.addEventListener('click', () => {
            document.body.classList.toggle('dark-theme');
            updateThemeLabel();
            try {
                localStorage.setItem('theme', document.body.classList.contains('dark-theme') ? 'dark' : 'light');
            } catch (error) {
                if (!(error instanceof DOMException) || !['SecurityError', 'QuotaExceededError'].includes(error.name)) throw error;
                if (themeStatus) {
                    themeStatus.textContent = 'Pamięć przeglądarki jest niedostępna. Motyw zmieni się tylko na tej stronie.';
                    themeStatus.hidden = false;
                }
            }
        });
    }

    const modified = document.getElementById('last-modified');
    if (modified) modified.textContent = document.lastModified;

    const filterInput = document.getElementById('dir-filter');
    const entries = Array.from(document.querySelectorAll('#dir-list [data-entry]'));
    const emptyState = document.getElementById('empty-state');
    if (!filterInput || !emptyState) return;

    const searchableEntries = entries.map(element => ({
        element,
        text: `${element.querySelector('.entry-name').textContent} ${element.dataset.keywords || ''}`
            .normalize('NFC').toLocaleLowerCase('pl')
    }));

    filterInput.addEventListener('input', () => {
        const query = filterInput.value.trim().normalize('NFC').toLocaleLowerCase('pl');
        let visibleCount = 0;
        searchableEntries.forEach(({ element, text }) => {
            element.hidden = !text.includes(query);
            if (!element.hidden) visibleCount += 1;
        });
        emptyState.textContent = entries.length === 0
            ? '(katalog nie zawiera innych plików ani podfolderów)'
            : '(brak pasujących elementów)';
        emptyState.hidden = visibleCount > 0;
    });
})();

const entryPath = window.location.pathname.replace(/\/+$/, '');
if (entryPath === '' || /\/wierzba$/.test(entryPath) || /~25_dawid$/.test(entryPath)) {
    window.location.replace('./dh/index.html');
}
