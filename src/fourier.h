#include <iostream>
#include <vector>

#include <complex>
#include <numbers>

#ifndef FOURIER_H
#define FOURIER_H

const float PI = acos(-1);
const std::complex<float> I(0, 1);

std::vector<std::complex<float>> DFT(const std::vector<float>& Polynomial) {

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

std::vector<float> InverseDFT(std::vector<std::complex<float>>& Xk) {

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