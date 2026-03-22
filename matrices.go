package main

import (
	"fmt"
	"math/rand"
	"time"
)

const N = 500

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

	for i := 0; i < N; i++ {
		for j := 0; j < N; j++ {
			for k := 0; k < N; k++ {
				C[i][j] += A[i][k] * B[k][j]
			}
		}
	}

	duration := time.Since(start)
	fmt.Println("Tiempo metodo clasico:", duration)
}
