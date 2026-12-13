const fs = require('node:fs/promises');

async function example() {
  try {
    const data = await fs.readFile('input.p2.txt', { encoding: 'utf8' });
    const lines = data.split("\n");

    const result = getTotalPoints(lines);

    console.log("Result is " + result);
  } catch (err) {
    console.log(err);
  }
}

example();

function getTotalPoints(lines) {
    let items = [];
    
    for (const line of lines) {
        //Card 5: 87 83 26 28 32 | 88 30 70 12 93 22 82 36
        const split = line.split('|');
        if(split.length != 2)
            return 0;

        const gameSplit = split[0].split(':');
        if(gameSplit.length != 2)
            return 0;

        const gameNb = parseInt(gameSplit[0].replace('Card', '').replace(':').trim());
        const correctNumStr = gameSplit[1].trim();
        const numbersStr = split[1].trim();

        const correct = getNumbers(correctNumStr);
        const numbers = getNumbers(numbersStr);

        items.push({
            gameNb,
            correct,
            numbers
        })
    }

    for (let idx = 0; idx < items.length; idx++) {
        const element = items[idx];
        const result = getGameNumbers(element.numbers, element.correct);
        let count = 1;
        let cloneCount;

        for (const gameNb of result) {
            const gameIdx = items.findIndex(i => i.gameNb == gameNb);
            
            if (gameIdx < 0)
                return -1;

            const clones = createClone(items[gameIdx], count);
            for (const clone of clones) 
                items = insertAtIndex(items, clone, gameIdx);
            count *= 2;

            cloneCount = clones.length;
        }
        break;
    }

    console.log(items);

    return items.length;
}

function getGameNumbers(numbers, correct) {
    let value = [];
    correct = [...correct];

    for (const number of numbers) {
        const idx = correct.indexOf(number);

        if(idx < 0)
            continue;

        correct[idx] = NaN;
        value.push(idx + 1)
    }

    return value;
}

function getNumbers(numbers) {
    return numbers.split(' ').map(n => parseInt(n.trim())).filter(n => !isNaN(n));
}

function createClone(item, count) {
    const arr = [];

    for (let i = 0; i < count; i++) 
        arr.push(Object.assign({}, item));
        
    return arr;
}

function insertAtIndex(array, item, index) {
    return [
        ...array.slice(0, index),
        item,
        ...array.slice(index)
    ];
}