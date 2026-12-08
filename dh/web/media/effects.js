'use strict';

(() => {
    const reduceMotion = window.matchMedia('(prefers-reduced-motion: reduce)').matches;

    if (!reduceMotion) {
        document.documentElement.classList.add('motion-ready');

        const revealTargets = document.querySelectorAll('header, .profile-links, main > section, footer');
        revealTargets.forEach((element, index) => {
            element.style.setProperty('--reveal-delay', `${Math.min(index * 55, 220)}ms`);
        });

        if ('IntersectionObserver' in window) {
            const observer = new IntersectionObserver(entries => {
                entries.forEach(entry => {
                    if (entry.isIntersecting) {
                        entry.target.classList.add('is-visible');
                        observer.unobserve(entry.target);
                    }
                });
            }, { threshold: 0.08 });

            revealTargets.forEach(element => observer.observe(element));
        } else {
            revealTargets.forEach(element => element.classList.add('is-visible'));
        }
    }

    document.addEventListener('keydown', event => {
        if (event.key === '/' && !event.metaKey && !event.ctrlKey && !event.altKey) {
            const filter = document.getElementById('dir-filter');
            if (filter) {
                event.preventDefault();
                filter.focus();
            }
        }
    });
})();
