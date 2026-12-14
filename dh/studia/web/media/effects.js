'use strict';

// Keep the only optional interaction event-driven; no scroll or animation work runs in the background.
document.addEventListener('keydown', event => {
    if (event.key !== '/' || event.metaKey || event.ctrlKey || event.altKey) return;
    const filter = document.getElementById('dir-filter');
    if (!filter) return;
    event.preventDefault();
    filter.focus();
});
