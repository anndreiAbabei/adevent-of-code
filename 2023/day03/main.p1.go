package main

import (
	"fmt"
	"os"
	"strings"
	"unicode"
)

func mainP1() {
	file, err := os.ReadFile("input.p1.txt")

	check(err)

	fileContent := string(file)

	lines := strings.Split(fileContent, "\n")

	curNum := 0
	sum := 0
	curNumIdx := -1

	for i := 0; i < len(lines); i++ {
		line := []rune(lines[i])

		for j := 0; j < len(line); j++ {
			chr := line[j]

			if unicode.IsDigit(chr) {
				curNum = curNum*10 + int(chr-'0')

				if curNumIdx < 0 {
					curNumIdx = j
				}

			} else {
				if curNum > 0 {
					if !isLonely(curNum, curNumIdx, i, lines) {
						sum += curNum
					}

					curNum = 0
					curNumIdx = -1
				}
			}
		}

		if curNum > 0 {
			if !isLonely(curNum, curNumIdx, i, lines) {
				sum += curNum
			}

			curNum = 0
			curNumIdx = -1
		}
	}

	fmt.Println("Result is", sum)
}

func getNumSize(curNum int) int {
	digits := 0

	for curNum > 0 {
		curNum /= 10
		digits++
	}

	return digits
}

func isLonely(number int, x int, y int, lines []string) bool {

	w := x + getNumSize(number)
	h := y + 1

	x--
	y--

	if x < 0 {
		x = 0
	}
	if y < 0 {
		y = 0
	}

	if w >= len(lines[0]) {
		w = len(lines[0]) - 1
	}
	if h >= len(lines) {
		h = len(lines) - 1
	}

	for yLoop := y; yLoop <= h; yLoop++ {
		line := []rune(lines[yLoop])
		for xInner := x; xInner <= w; xInner++ {
			chr := line[xInner]

			if chr != '.' && !unicode.IsDigit(chr) {
				return false
			}
		}
	}

	return true
}

func check(e error) {
	if e != nil {
		panic(e)
	}
}
