document.addEventListener('DOMContentLoaded', () => {
  if (window.lucide) window.lucide.createIcons();

  const toast = document.querySelector('.toast');
  let toastTimer;
  function notify(message) {
    if (!toast) return;
    toast.querySelector('span').textContent = message;
    toast.classList.add('show');
    clearTimeout(toastTimer);
    toastTimer = setTimeout(() => toast.classList.remove('show'), 1800);
  }

  document.querySelectorAll('[data-demo-action]').forEach(button => {
    button.addEventListener('click', () => notify(button.dataset.demoAction));
  });

  const search = document.querySelector('[data-search]');
  const field = document.querySelector('[data-field]');
  const rows = [...document.querySelectorAll('tbody tr')];
  const count = document.querySelector('[data-result-count]');

  function filterRows() {
    if (!search) return;
    const keyword = search.value.trim().toLowerCase();
    const index = Number(field?.value ?? -1);
    let visible = 0;
    rows.forEach(row => {
      const cells = [...row.cells];
      const text = index < 0 ? row.textContent : cells[index]?.textContent ?? '';
      const matched = text.toLowerCase().includes(keyword);
      row.hidden = !matched;
      if (matched) visible += 1;
    });
    if (count) count.textContent = visible;
  }

  search?.addEventListener('input', filterRows);
  field?.addEventListener('change', filterRows);

  document.querySelectorAll('[data-nav]').forEach(item => {
    item.addEventListener('click', event => {
      event.preventDefault();
      document.querySelectorAll('[data-nav]').forEach(node => node.classList.remove('active'));
      item.classList.add('active');
      notify(`已切换到${item.dataset.nav}`);
    });
  });
});
