const labs = {
    counting: {
        input: '4 2 4 1 2',
        steps(values) {
            const counts = Array(21).fill(0);
            const result = [];
            const frames = [];
            for (const value of values) {
                counts[value]++;
                frames.push(['Считаем ' + value, counts.flatMap((count, key) => count ? [key + '/' + count] : [])]);
            }
            for (const [key, count] of counts.entries()) {
                if (!count) continue;
                result.push(...Array(count).fill(key));
                frames.push(['Добавляем ' + count + ' элементов со значением ' + key, [...result]]);
            }
            return frames;
        }
    },
    radix: {
        input: '17 4 21 12 3',
        steps(values) {
            const frames = [['Исходный массив', values]];
            let order = values;
            for (let place = 1; place <= Math.max(...values); place *= 10) {
                const bins = Array.from({length: 10}, () => []);
                for (const value of order) bins[Math.floor(value / place) % 10].push(value);
                order = bins.flat();
                frames.push(['Устойчивый проход по разряду ' + place, order]);
            }
            return frames;
        }
    },
    buckets: {
        input: '8 1 3 2',
        steps(values) {
            const low = Math.min(...values), high = Math.max(...values);
            if (low === high) return [['Все значения равны. Разрыв равен 0', values]];
            const width = (high - low) / values.length;
            const bins = Array.from({length: values.length}, () => []);
            const frames = [];
            for (const value of values) {
                const index = Math.min(bins.length - 1, Math.floor((value - low) / width));
                bins[index].push(value);
                frames.push(['Помещаем ' + value + ' в корзину ' + index, bins.map(bin => bin.length ? Math.min(...bin) + '…' + Math.max(...bin) : '·')]);
            }
            let best = 0, previous = low;
            for (const bin of bins) {
                if (!bin.length) continue;
                const gap = Math.min(...bin) - previous;
                best = Math.max(best, gap);
                previous = Math.max(...bin);
                frames.push(['Разрыв ' + gap + '. Текущий максимум ' + best, ['!' + best]]);
            }
            return frames;
        }
    },
    binary: {
        input: '2 1 2 2 2 5',
        steps([target, ...values]) {
            if (!values.length || values.some((value, index) => index && value < values[index - 1])) {
                throw Error('Укажи x, затем хотя бы один элемент отсортированного массива.');
            }
            const frames = [];
            const bounds = [false, true].map(strict => {
                let left = 0, right = values.length;
                while (left < right) {
                    const mid = Math.floor((left + right) / 2);
                    frames.push([`Ищем первое ${strict ? '>' : '≥'} ${target}. Проверяем индекс ${mid}`, values.map((value, index) => (index === mid ? '!' : index >= left && index < right ? '+' : '') + value)]);
                    if (values[mid] < target || (strict && values[mid] === target)) left = mid + 1;
                    else right = mid;
                }
                return left;
            });
            frames.push([`Вхождения ${target} занимают [${bounds[0]}, ${bounds[1]}). Их число равно ${bounds[1] - bounds[0]}`, values.map((v, i) => (i >= bounds[0] && i < bounds[1] ? '!' : '') + v)]);
            return frames;
        }
    },
    merge: {
        input: '4 2 3 1',
        steps(values) {
            const frames = [['Исходный массив', values]];
            let inversions = 0;
            function sort(part) {
                if (part.length < 2) return part;
                const middle = Math.floor(part.length / 2);
                const left = sort(part.slice(0, middle)), right = sort(part.slice(middle));
                let i = 0, j = 0;
                const result = [];
                frames.push(['Сливаем две части', [...left, '|', ...right]]);
                while (i < left.length && j < right.length) {
                    if (left[i] <= right[j]) result.push(left[i++]);
                    else {
                        inversions += left.length - i;
                        result.push(right[j++]);
                    }
                    frames.push(['Заполняем буфер. Инверсий найдено ' + inversions, [...result, '·', ...left.slice(i), '|', ...right.slice(j)]]);
                }
                return result.concat(left.slice(i), right.slice(j));
            }
            const sorted = sort(values);
            frames.push(['Массив отсортирован. Инверсий ' + inversions, sorted]);
            return frames;
        }
    }
};

for (const [id, lab] of Object.entries(labs)) {
    const section = document.getElementById(id);
    const details = node('details', 'custom-lab');
    details.innerHTML = `<summary>Попробовать свои числа</summary>
        <form><label>${id === 'binary' ? 'Сначала x, затем отсортированный массив' : id === 'radix' ? 'Целые числа от 0 до 999. В этом примере разряды десятичные.' : 'Целые числа от 0 до 20'}<input name="values" autocomplete="off"></label>
        <button type="submit">Построить шаги</button></form>
        <p class="lab-caption" aria-live="polite"></p><div class="diagram"></div>
        <div class="controls"><button type="button">Назад</button><button type="button">Дальше</button></div>`;
    section.querySelector(".theory-demo").append(details);
    const form = details.querySelector('form');
    form.elements.values.value = lab.input;
    const caption = details.querySelector('.lab-caption');
    const diagram = details.querySelector('.diagram');
    const [back, next] = details.querySelectorAll('.controls button');
    let frames = [], index = 0;
    function render() {
        const [title, values] = frames[index];
        caption.textContent = `Шаг ${index + 1} из ${frames.length} · ${title}`;
        const row = node('div', 'track');
        cells(row, values.join(' '));
        diagram.replaceChildren(row);
        back.disabled = index === 0;
        next.disabled = index === frames.length - 1;
    }
    function load() {
        const numbers = form.elements.values.value.trim().split(/[\s,]+/);
        const limit = id === 'radix' ? 999 : 20;
        try {
            if (numbers.length > 12 || numbers.some(number => !/^\d+$/.test(number) || Number(number) > limit)) {
                throw Error(`Укажи от 1 до 12 целых чисел от 0 до ${limit}.`);
            }
            frames = lab.steps(numbers.map(Number));
            index = 0;
            render();
        } catch (error) {
            caption.textContent = error.message;
            diagram.replaceChildren();
            back.disabled = next.disabled = true;
        }
    }
    form.addEventListener('submit', event => { event.preventDefault(); load(); });
    back.addEventListener('click', () => { index--; render(); });
    next.addEventListener('click', () => { index++; render(); });
    load();
}

const theoryExamples = {
    heap: [
        ['Исходная max-куча', 'tree:5|3 4'],
        ['Вставляем 8 в первый свободный лист', 'tree:5|3 4|!8 · · ·'],
        ['Меняем 8 с родителем 3', 'tree:5|!8 4|3 · · ·'],
        ['Меняем 8 с корнем 5', 'tree:!8|5 4|3 · · ·'],
        ['Удаляем максимум 8 и переносим последний лист в корень', 'tree:!3|5 4'],
        ['Меняем 3 с большим ребёнком 5', 'tree:!5|3 4'],
    ],
    avl: [
        ['20 находится слева от 30', 'tree:30|20 ·'],
        ['10 вставляется слева от 20. Баланс 30 равен +2', 'tree:!30|20 ·|!10 · · ·'],
        ['Правый поворот поднимает 20, а 30 становится правым ребёнком', 'tree:!20|10 30'],
        ['Высоты обоих поддеревьев равны 1. Баланс корня равен 0', 'tree:20|+10 +30'],
    ],
    segment: [
        ['Листья хранят исходные значения', 'tree:·|· ·|2 1 4 3'],
        ['Внутренние вершины складывают значения детей', 'tree:!10|3 7|2 1 4 3'],
        ['Запрос позиций 2–4 берёт два узла. Ответ 1 + 7 = 8', 'tree:10|3 !7|2 !1 4 3'],
        ['Заменяем значение второй позиции на 5', 'tree:10|3 7|2 !5 4 3'],
        ['Пересчитываем путь от изменённого листа к корню', 'tree:!14|!7 7|2 !5 4 3'],
    ],
};

for (const [id, frames] of Object.entries(theoryExamples)) {
    const panel = document.querySelector(`[data-demo="${id}"]`);
    const caption = node('p', 'lab-caption');
    caption.setAttribute('aria-live', 'polite');
    const diagram = node('div', 'diagram');
    const controls = node('div', 'controls');
    const back = node('button', '', 'Назад');
    const next = node('button', 'next', 'Дальше');
    let index = 0;
    function render() {
        const [title, spec] = frames[index];
        caption.textContent = `Шаг ${index + 1} из ${frames.length} · ${title}`;
        draw(diagram, spec, '');
        back.disabled = index === 0;
        next.disabled = index === frames.length - 1;
    }
    back.addEventListener('click', () => { index--; render(); });
    next.addEventListener('click', () => { index++; render(); });
    controls.append(back, next);
    panel.append(caption, diagram, controls);
    render();
}
