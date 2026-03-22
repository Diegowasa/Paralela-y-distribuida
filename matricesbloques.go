package main

import (
	"fmt"
	"math/rand"
	"time"
)

const N = 500
const BLOCK = 32

func min(a, b int) int {
	if a < b {
		return a
	}
	return b
}

func main() {
	A := make([][]float64, N)
	B := make([][]float64, N)
	C := make([][]float64, N)

	for i := 0; i < N; i++ {
		A[i] = make([]float64, N)
		B[i] = make([]float64, N)
		C[i] = make([]float64, N)

		for j := 0; j < N; j++ {
			A[i][j] = float64(rand.Intn(10) + 1)
			B[i][j] = float64(rand.Intn(10) + 1)
			C[i][j] = 0
		}
	}

	start := time.Now()

	for ii := 0; ii < N; ii += BLOCK {
		for jj := 0; jj < N; jj += BLOCK {
			for kk := 0; kk < N; kk += BLOCK {

				for i := ii; i < min(ii+BLOCK, N); i++ {
					for j := jj; j < min(jj+BLOCK, N); j++ {
						for k := kk; k < min(kk+BLOCK, N); k++ {
							C[i][j] += A[i][k] * B[k][j]
						}
					}
				}

			}
		}
	}

	duration := time.Since(start)
	fmt.Println("Tiempo metodo por bloques:", duration)
}
