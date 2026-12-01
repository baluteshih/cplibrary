/* cplibrary documentation UI. Search runs locally; no analytics or API requests. */
(() => {
  'use strict';
  const base = document.body.dataset.baseurl || '';
  const kind = document.body.dataset.kind;
  const $ = (selector) => document.querySelector(selector);
  const $$ = (selector) => [...document.querySelectorAll(selector)];
  $$('[data-nav]').forEach(a => { if (a.dataset.nav === kind) { a.classList.add('active'); a.setAttribute('aria-current', 'page'); } });
  $('.mobile-menu').addEventListener('click', (event) => {
    const open = $('.sidebar').classList.toggle('open');
    event.currentTarget.setAttribute('aria-expanded', String(open));
  });
  const cards = $$('.category-card');
  const testGroups = JSON.parse($('#test-groups')?.textContent || 'null') || {};
  const catalogRoot = base + (kind === 'tests' ? '/tests/' : '/');
  let category = new URLSearchParams(location.search).get('category') || '';
  let testStatus = 'all';
  const belongsTo = (directory, selected) => !selected || directory === selected || directory.startsWith(selected + '/');
  function applyCatalogFilters() {
    let visibleTotal = 0, total = 0;
    cards.forEach(card => {
      const matchesCategory = belongsTo(card.dataset.category, category);
      const rows = [...card.querySelectorAll('li')];
      const visible = rows.filter(row => {
        const matchesStatus = kind !== 'tests' || testStatus === 'all' || row.dataset.testStatus === testStatus;
        row.hidden = !matchesCategory || !matchesStatus;
        return !row.hidden;
      }).length;
      card.hidden = visible === 0;
      card.querySelector('.count').textContent = visible === rows.length ? rows.length : `${visible} / ${rows.length}`;
      total += rows.length;
      visibleTotal += visible;
    });
    const message = $('#test-filter-message') || $('#catalog-filter-message');
    if (message) message.textContent = `Showing ${visibleTotal} of ${total} ${kind === 'tests' ? 'tests' : 'files'}${category ? ' in ' + category : ''}.`;
    $$('#sidebar-nav [data-category-filter]').forEach(link => {
      const active = link.dataset.categoryFilter === category;
      link.classList.toggle('current', active);
      if (active) link.setAttribute('aria-current', 'true');
      else link.removeAttribute('aria-current');
    });
  }
  function categoryLink(link, selected) {
    link.dataset.categoryFilter = selected;
    const url = new URL(catalogRoot, location.origin);
    if (selected) url.searchParams.set('category', selected);
    link.href = url.pathname + url.search;
    if (cards.length || $('#catalog-filter-message') || $('#test-filter-message')) {
      link.addEventListener('click', event => {
        if (event.button !== 0 || event.ctrlKey || event.metaKey || event.shiftKey || event.altKey) return;
        event.preventDefault();
        category = selected;
        history.pushState(null, '', link.href);
        applyCatalogFilters();
      });
    }
  }
  categoryLink($('#all-categories'), '');
  function buildCategoryNav(entries) {
    const directories = [...new Set(entries.map(entry => entry.directory))].sort();
    const groups = new Set();
    directories.forEach(directory => {
      groups.add(directory);
      if (kind === 'library' && directory !== '.') {
        const parts = directory.split('/');
        for (let i = 1; i < parts.length; ++i) groups.add(parts.slice(0, i).join('/'));
      }
    });
    $('#category-nav').replaceChildren();
    [...groups].sort().forEach(group => {
      const link = document.createElement('a');
      link.textContent = group === '.' ? 'Root' : kind === 'library' ? group.split('/').pop() : group;
      link.title = group;
      if (kind === 'library') link.style.paddingLeft = `${10 + 12 * (group.split('/').length - 1)}px`;
      categoryLink(link, group);
      const count = document.createElement('span');
      count.textContent = entries.filter(entry => belongsTo(entry.directory, group)).reduce((sum, entry) => sum + entry.count, 0);
      link.append(count);
      $('#category-nav').append(link);
    });
    applyCatalogFilters();
  }
  if (cards.length) buildCategoryNav(cards.map(card => ({directory:card.dataset.category, count:card.querySelectorAll('li').length})));
  else applyCatalogFilters();
  window.addEventListener('popstate', () => {
    category = new URLSearchParams(location.search).get('category') || '';
    applyCatalogFilters();
  });
  $$('[data-test-filter]').forEach(button => button.addEventListener('click', () => {
    testStatus = button.dataset.testFilter;
    $$('[data-test-filter]').forEach(b => b.setAttribute('aria-pressed', String(b === button)));
    applyCatalogFilters();
  }));
  const headings = $$('main h2, main h3').filter(h => !h.closest('.category-card'));
  headings.forEach((h, i) => {
    if (!h.id) h.id = `heading-${i}`;
    const a = document.createElement('a'); a.href = '#' + h.id; a.textContent = h.textContent; $('#toc-links').append(a);
  });
  $$('[data-code]').forEach(button => button.addEventListener('click', () => {
    $$('[data-code]').forEach(b => b.setAttribute('aria-pressed', String(b === button)));
    $$('[data-panel]').forEach(panel => { panel.hidden = panel.dataset.panel !== button.dataset.code; });
  }));
  if (location.hash === '#bundled') $('[data-code="bundled"]')?.click();
  $('#copy-code')?.addEventListener('click', async () => {
    const code = $('[data-panel]:not([hidden]) pre');
    try {
      await navigator.clipboard.writeText(code.textContent);
      $('#copy-message').textContent = 'Copied.';
    } catch {
      const range = document.createRange(); range.selectNodeContents(code);
      getSelection().removeAllRanges(); getSelection().addRange(range);
      $('#copy-message').textContent = 'Code selected. Press Ctrl/Cmd+C to copy.';
    }
  });
  const normalize = text => text.replace(/([a-z])([A-Z])/g, '$1 $2').replace(/[_/.-]+/g, ' ').toLowerCase();
  let documents = [], fuse, filter = kind, selected = -1;
  const dialog = $('#search-dialog'), input = $('#search-input'), results = $('#search-results'), message = $('#search-message');
  const indexReady = fetch(base + '/search-index.json').then(r => {
    if (!r.ok) throw new Error('index'); return r.json();
  }).then(items => {
    documents = items.map(item => ({...item, titleKey: normalize(item.title), apiNames: [...item.text.matchAll(/\b([A-Za-z_]\w*)\s*\(/g)].map(match => normalize(match[1])), pathKey: normalize(item.path), textKey: normalize(item.text), aliases: normalize((item.aliases || []).join(' '))}));
    fuse = new Fuse(documents, {includeScore:true, ignoreLocation:true, threshold:0.35, minMatchCharLength:2, keys:[{name:'titleKey',weight:0.35},{name:'pathKey',weight:0.20},{name:'apiNames',weight:0.05},{name:'aliases',weight:0.22},{name:'textKey',weight:0.15},{name:'summary',weight:0.03}]});
    if (!cards.length) {
      const entries = documents.filter(d => d.kind === kind).map(d => {
        const parent = d.path.includes('/') ? d.path.slice(0, d.path.lastIndexOf('/')) : '.';
        return {directory:kind === 'tests' ? (testGroups[parent] || parent) : parent, count:1};
      });
      buildCategoryNav(entries);
    }
    render();
  }).catch(() => { message.textContent = 'Search could not load. Reload the page or browse the categories.'; });
  function setFilter(value) {
    filter = value;
    $$('[data-filter]').forEach(b => b.setAttribute('aria-pressed', String(b.dataset.filter === value)));
    render();
  }
  function select(index, scroll = true) {
    const links = [...results.querySelectorAll('a')]; selected = index;
    links.forEach((a, i) => a.classList.toggle('selected', i === selected));
    if (scroll) links[selected]?.scrollIntoView({block:'nearest'});
  }
  function render() {
    if (!fuse) return;
    const query = normalize(input.value.trim()); results.replaceChildren(); selected = -1;
    if (!query) { message.textContent = 'Search by name, path, or function.'; return; }
    const hits = fuse.search(query).filter(hit => filter === 'all' || hit.item.kind === filter);
    hits.sort((a,b) => {
      const rank = d => d.titleKey === query || d.pathKey === query ? 0 : d.apiNames.includes(query) ? 1 : d.titleKey.startsWith(query) ? 2 : 3;
      return rank(a.item)-rank(b.item) || a.score-b.score;
    });
    message.textContent = hits.length ? `${hits.length} results${hits.length > 30 ? " (showing 30)" : ""}` : 'No results. Try a shorter query or another search scope.';
    hits.slice(0,30).forEach(({item}) => {
      const a=document.createElement('a'); a.href=item.url;
      const title=document.createElement('strong'); title.textContent=item.title===item.path?item.title.split('/').pop():item.title;
      const path=document.createElement('small'); path.textContent=`${item.kind === 'tests' ? 'TEST' : 'LIBRARY'} · ${item.path}`;
      const summary=document.createElement('p'); summary.textContent=item.summary.slice(0,110);
      a.append(title,path,summary); results.append(a);
    });
    if (hits.length) select(0,false);
  }
  $('#open-search').addEventListener('click', () => { dialog.showModal(); input.focus(); indexReady.then(render); });
  dialog.addEventListener('click', event => { if (event.target === dialog) { const r=dialog.getBoundingClientRect(); if(event.clientX<r.left||event.clientX>r.right||event.clientY<r.top||event.clientY>r.bottom) dialog.close(); } });
  $$('[data-filter]').forEach(b => b.addEventListener('click', () => setFilter(b.dataset.filter)));
  input.addEventListener('input', render);
  dialog.addEventListener('keydown', event => {
    const links=[...results.querySelectorAll('a')];
    if (event.key === 'ArrowDown' || event.key === 'ArrowUp') { event.preventDefault(); if(links.length) select((selected+(event.key==='ArrowDown'?1:-1)+links.length)%links.length); }
    if (event.key === 'Enter' && event.target === input) { event.preventDefault(); links[selected]?.click(); }
  });
  document.addEventListener('keydown', event => { if ((event.metaKey||event.ctrlKey)&&event.key.toLowerCase()==='k') {event.preventDefault();if(dialog.open)dialog.close();else $('#open-search').click();} });
  setFilter(kind);
})();
