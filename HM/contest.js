const diagrams = {
    '1/1': ['Ввод:Анна/30 Борис/20 Вера/30 Илья/25','Частоты:20/1 25/1 30/2','Старт:20/0 25/1 30/2','Массив:Борис · !Анна ·','Массив:Борис !Илья Анна !Вера','Массив:Борис Илья Анна Вера'],
    '1/2': ['bars:8 1 3 2','Ключи:8 1 3 2','bars:8 1 3 2','bars:2 3 8 1','bars:1 2 3 8','Разрывы:1 1 !5','Ответ:!5'],
    '1/2_1': ['bars:8 1 3 2','Границы:!1 8/макс.','Корзины:1…2/0 3/1 ·/2 8/3','Разрывы:1 !5','Ответ:!5'],
    '1/3': ['Массив:1 2 2 2 5','≥ 2:1 !2 2 2 5','> 2:1 2 2 2 !5','Вхождения:1 +2 +2 +2 5','Границы:1 4 !3'],
    '1/4': ['Поток:5 1 8 2','MaxHeap:!5|MinHeap:·','MaxHeap:!1|MinHeap:5','MaxHeap:!5 1|MinHeap:8','MaxHeap:!2 1|MinHeap:5 8','Медианы:5 1 5 2'],
    '1/5': ['Вставки:30 20 10','tree:30|20 ·|10 · · ·','tree:!20|10 30','tree:!20|10 30','tree:+20|+10 30','tree:!30|10 ·','tree:!30|10 ·','Вывод:20 2 30'],
    '1/6': ['Ввод:30/a 3/k','Диапазон:1/left 4294967296/right'],
    '2/1': ['bars:4 2 3 1','Левая:4 2|Правая:3 1','Левая:2 4|Правая:1 3','Буфер:!1 · · ·','Буфер:1 2 !3 ·','bars:1 2 3 4','Инверсии:!5'],
    '2/2': ['События:2 5 5','Время:2 3 5','tree:3|1 2|1 0 2 0','Время:2 +3 +5','tree:3|1 2|1 !0 !2 0','tree:3|!1 2|1 0 !2 0','Вывод:2 3'],
    '2/3': ['Места:+1 +1 +1 +1 +1','tree:5|4 1|2 2 1 0|1 1 1 1 1 0 0 0','tree:!5|!4 1|2 !2 1 0|1 1 !1 1 1 0 0 0','Места:+1 +1 !0 +1 +1','Места:+1 +1 0 !0 +1','Места:+1 +1 !1 0 +1','Места:+1 +1 !0 0 +1','Вывод:3 4 3'],
    '2/4': ['bars:7 4 9 2','tree:2|4 2|7 4 9 2','tree:2|4 !2|7 !4 9 2','tree:!4|4 !8|7 4 9 !8','tree:4|4 !8|7 !4 9 8','Вывод:2 4'],
    '2/5': ['Места:0 0 0 0 0 0 0 0','Места:0 0 0 0 0 0 0 0','Места:+1 +1 +1 +1 0 0 0 0','Места:+1 +1 +1 +1 +1 +1 0 0','Места:!1 !1 !1 !1 !1 !1 0 0','Места:+1 !1 !1 +1 +1 +1 0 0','Места:+1 !0 !0 +1 +1 +1 0 0','Запрос:0 0 !1 !1 !1 0','Вывод:6 3'],
};

function node(tag, className, text = '') {
    const result = document.createElement(tag);
    result.className = className;
    result.textContent = text;
    return result;
}

function cells(row, values) {
    for (const token of values.split(' ')) {
        const [value, caption] = token.replace(/^[!+]/, '').split('/');
        const appearance = token.startsWith('!') ? 'mark' : token.startsWith('+') ? 'on' : (value === '·' || value === '0') ? 'off' : '';
        const cell = node('span', 'cell ' + appearance, value);
        if (caption) cell.append(node('small', '', caption));
        row.append(cell);
    }
}

function draw(panel, spec, state) {
    panel.replaceChildren();
    if (spec?.startsWith('bars:')) {
        const values = spec.slice(5).split(' ').map(Number);
        const row = node('div', 'bar-row');
        for (const value of values) {
            const bar = node('span', 'bar', value);
            const fill = node('i', '');
            fill.style.height = 72 * value / Math.max(...values) + 'px';
            bar.append(fill);
            row.append(bar);
        }
        panel.append(row);
    } else if (spec?.startsWith('tree:')) {
        const tree = node('div', 'tree');
        for (const values of spec.slice(5).split('|')) {
            const level = node('div', 'level');
            cells(level, values);
            tree.append(level);
        }
        panel.append(tree);
    } else if (spec) {
        for (const track of spec.split('|')) {
            const [label, values] = track.split(':');
            const row = node('div', 'track');
            row.append(node('span', 'track-label', label));
            cells(row, values);
            panel.append(row);
        }
    } else {
        const interval = state.match(/→ \[(\d+), (\d+)\]/);
        if (!interval) return;
        const [, left, right] = interval.map(Number);
        const track = node('div', 'track');
        track.append(node('span', 'track-label', 'Диапазон'));
        cells(track, left <= right ? `${left}/left ${right}/right` : '!∅');
        const scale = node('div', 'interval');
        const remaining = node('span', '');
        remaining.style.left = (left - 1) / 4294967296 * 100 + '%';
        remaining.style.width = left <= right ? (right - left + 1) / 4294967296 * 100 + '%' : '0';
        if (left > right) remaining.hidden = true;
        scale.append(remaining);
        panel.append(track, scale);
    }
}

const pageContest = document.querySelector('header [aria-current]')?.textContent.match(/Контест ([12])/)?.[1];
for (const widget of document.querySelectorAll('.grid')) {
    const article = widget.closest('article');
    const contest = article.dataset.contest || pageContest;
    const task = article.dataset.task || article.id.slice(5);
    const trace = JSON.parse(widget.querySelector('script').textContent);
    const lines = [...widget.querySelectorAll('.line')];
    const slider = widget.querySelector('input');
    const [first, back, next, play] = widget.querySelectorAll('button');
    const code = widget.querySelector('.source');
    let timer;
    function stop() {
        clearInterval(timer);
        timer = undefined;
        play.textContent = 'Авто';
        play.setAttribute('aria-pressed', 'false');
    }
    function render() {
        const index = Number(slider.value);
        const [start, end, title, state] = trace[index];
        widget.querySelector('h3').textContent = title;
        widget.querySelector('.state').textContent = state;
        const spec = contest === '1' && task === '6' && index === trace.length - 1
            ? 'Ответ:!3' : diagrams[contest + '/' + task]?.[index];
        draw(widget.querySelector('.diagram'), spec, state);
        widget.querySelector('.progress').textContent = `Шаг ${index + 1} из ${trace.length} · строки ${start}–${end}`;
        slider.setAttribute('aria-valuetext', `Шаг ${index + 1} из ${trace.length}`);
        first.disabled = back.disabled = index === 0;
        next.disabled = index === trace.length - 1;
        if (next.disabled) stop();
        lines.forEach((line, i) => line.classList.toggle('active', i + 1 >= start && i + 1 <= end));
        code.scrollTop = lines[start - 1].offsetTop - lines[0].offsetTop;
    }
    function go(index) {
        slider.value = index;
        render();
    }
    slider.addEventListener('input', () => { stop(); render(); });
    first.addEventListener('click', () => { stop(); go(0); });
    back.addEventListener('click', () => { stop(); go(Number(slider.value) - 1); });
    next.addEventListener('click', () => { stop(); go(Number(slider.value) + 1); });
    play.addEventListener('click', () => {
        if (timer !== undefined) {
            stop();
            return;
        }
        if (next.disabled) go(0);
        play.textContent = 'Пауза';
        play.setAttribute('aria-pressed', 'true');
        timer = setInterval(() => go(Number(slider.value) + 1), 1600);
    });
    stop();
    render();
}
