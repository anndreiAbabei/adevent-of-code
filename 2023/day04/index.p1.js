const fs = require('node:fs/promises');

async function example() {
  try {
    const data = await fs.readFile('input.p1.txt', { encoding: 'utf8' });
    const lines = data.split("\n");

    const result = getTotalPoints(lines);

    console.log("Result is " + result);
  } catch (err) {
    console.log(err);
  }
}

example();

function getTotalPoints(lines) {
    let sum = 0;

    for (const line of lines) {
        sum += getPoints(line);
    }

    return sum;
}

function getPoints(line) {
    const split = line.split('|');

    if(split.length != 2)
        return 0;

    const correctNumStr = split[0].split(':')[1].trim();
    const numbersStr = split[1].trim();

    const correct = getNumbers(correctNumStr);
    const numbers = getNumbers(numbersStr);

    let value = 0;

    for (const number of numbers) {
        const idx = correct.indexOf(number);

        if(idx < 0)
            continue;

        correct.splice(idx, 1);
        value = value > 0 
                    ? value * 2
                    : 1;
    }

    return value;
}

function getNumbers(numbers) {
    return numbers.split(' ').map(n => parseInt(n.trim())).filter(n => !isNaN(n));
}