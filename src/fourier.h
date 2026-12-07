#include <iostream>
#include <vector>

#include <complex>
#include <cmath>
#include <numbers>

#ifndef FOURIER_H
#define FOURIER_H

const float PI = acos(-1);
const std::complex<float> I(0, 1);

size_t FindNextPowerOfTwo(int n) {

    if (n <= 0) return 0;

    size_t powerOfTwo = 1;
    while (powerOfTwo < n) {
        powerOfTwo = powerOfTwo << 1;
    }

    return powerOfTwo;

}
inline std::vector<std::complex<float>> ConvertDiscreteVectorToComplexVector(const std::vector<float>& Floats) {

    std::vector<std::complex<float>> ComplexNumbers(Floats.size());
    for (int i = 0; i < Floats.size(); ++i) {
        ComplexNumbers[i] = std::complex(Floats[i], 0.0f);
    }

    return ComplexNumbers;

}

void FFT(std::vector<std::complex<float>>& Xk) {

    size_t N = Xk.size();
    if (N <= 1) return;

    std::vector<std::complex<float>> odds(N / 2);
    std::vector<std::complex<float>> evens(N / 2);
    for (size_t i = 0; i < N / 2; ++i) {
        odds[i] = Xk[(2 * i) + 1];
        evens[i] = Xk[(2 * i)];
    }

    FFT(odds);
    FFT(evens);

    for (size_t k = 0; k < N / 2; ++k) {

        double angle = (-2.0f) * PI * k / N;

        std::complex<float> twiddle((float)std::cos(angle), (float)std::sin(angle));
        std::complex<float> t = twiddle * odds[k];

        Xk[k] = evens[k] + t;
        Xk[k + N / 2] = evens[k] - t;

    }

}

inline std::vector<std::complex<float>> FFTHelper(const std::vector<float>& Polynomial) {

    std::vector<std::complex<float>> Xk = ConvertDiscreteVectorToComplexVector(Polynomial);
    FFT(Xk);
    return Xk;

}

inline std::vector<float> InverseFFTHelper(std::vector<std::complex<float>> Xk) {

    size_t N = Xk.size();
    std::vector<float> Polynomial(N);

    for (size_t i = 0; i < N; ++i) {
        Xk[i] = std::conj(Xk[i]);
    }

    FFT(Xk);

    for (size_t i = 0; i < N; ++i) {
        std::complex<float> reconjugated_complex = std::conj(Xk[i]);
        Polynomial[i] = reconjugated_complex.real() / static_cast<float>(N);
    }

    return Polynomial;

}

inline std::vector<std::complex<float>> DFT(const std::vector<float>& Polynomial) {

    int N = Polynomial.size();
    
    std::vector<std::complex<float>> Xk;
    
    for (int k = 0; k < N; ++k) {

        std::complex<float> CumulativeSum = 0;
        std::complex<float> base, coeff, exponent, result;

        for (int n = 0; n < N; ++n) {
            
            
            base = Polynomial[n];

            exponent = (-2.0f) * (PI * I * float(k) * (float)n);
            exponent /= (float)N;
            coeff = std::exp(exponent);

            result = base * coeff;
            CumulativeSum += result;

        }

        Xk.push_back(CumulativeSum);

    }

    for (int i = 0; i < Xk.size(); ++i) {

        printf("Amplitude: %f\n", std::abs(Xk[i]));
        printf("Phase: %f\n\n", std::arg(Xk[i]));

    }

    return Xk;

}

inline std::vector<float> InverseDFT(std::vector<std::complex<float>>& Xk) {

    int N = Xk.size();

    std::vector<float> Polynomial;

    for (int n = 0; n < N; ++n) {

        std::complex<float> CumulativeSum = 0;
        std::complex<float> base, coeff, exponent, result;

        for (int k = 0; k < N; ++k) {

            base = Xk[k];

            exponent = (2.0f) * (PI * I * (float)k * (float)n);
            exponent /= (float)N;
            coeff = std::exp(exponent);
                

            result = base * coeff;
            CumulativeSum += result;

        }

        Polynomial.push_back(CumulativeSum.real() / (float)N);

    }

    return Polynomial;

}

#endif