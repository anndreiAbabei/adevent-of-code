package main

import (
	"fmt"
	"os"
	"strings"
	"unicode"
)

type location struct {
	x, y int
}

func mainP2() {
	file, err := os.ReadFile("input.p2.txt")

	check(err)

	fileContent := string(file)

	matrix := stringToRuneMatrix(fileContent)
	gears := getGears(matrix)
	sum := 0

	for _, gear := range gears {
		sum += getGearRatio(gear, matrix)
	}

	fmt.Println("Result is", sum)
}

func stringToRuneMatrix(str string) [][]rune {
	lines := strings.Split(str, "\n")

	matrix := make([][]rune, len(lines))

	for i, line := range lines {
		matrix[i] = []rune(line)
	}

	return matrix
}

func getGears(matrix [][]rune) []location {
	var locations []location

	for y, line := range matrix {
		for x, chr := range line {
			if chr == '*' {
				locations = append(locations, location{x, y})
			}
		}
	}

	return locations
}

func getGearRatio(gear location, matrix [][]rune) int {
	numbers := getGearNumbers(gear, matrix)

	if len(numbers) != 2 {
		return 0
	}

	return numbers[0] * numbers[1]
}

func getGearNumbers(gear location, matrix [][]rune) []int {
	x := gear.x
	y := gear.y
	var numbers []int

	if y > 0 {
		numbers = append(numbers, getNonLineGearNumbers(x, matrix[y-1])...)
	}
	if y < len(matrix)-1 {
		numbers = append(numbers, getNonLineGearNumbers(x, matrix[y+1])...)
	}

	numbers = append(numbers, getLineGearNumbers(x, matrix[y])...)

	return numbers
}

func getNonLineGearNumbers(x int, line []rune) []int {
	if unicode.IsDigit(line[x]) {
		return []int{getNumber(x, line)}
	}

	return getLineGearNumbers(x, line)
}

func getLineGearNumbers(x int, line []rune) []int {
	var numbers []int

	if x > 0 && unicode.IsDigit(line[x-1]) {
		numbers = append(numbers, getNumber(x-1, line))
	}
	if x < len(line)-1 && unicode.IsDigit(line[x+1]) {
		numbers = append(numbers, getNumber(x+1, line))
	}

	return numbers
}

func getNumber(x int, line []rune) int {
	for x > 0 {
		if unicode.IsDigit(line[x-1]) {
			x--
		} else {
			break
		}
	}

	l := x
	for l < len(line) && unicode.IsDigit(line[l]) {
		l++
	}

	n := 0

	for ; x <= l; x++ {
		if unicode.IsDigit(line[x]) {
			n = n*10 + int(line[x]-'0')
		}
	}

	return n
}
