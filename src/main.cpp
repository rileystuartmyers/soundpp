#include <iostream>
#include <vector>
#include <cmath>

#include <sndfile.hh>
#include "fourier.h"


#include "../include/matplotlibcpp.h"
namespace plt = matplotlibcpp;


template<typename T>
void printLine(T line) {
    std::cout << line << "\n";
};

template<typename T>
void printVec(std::vector<T> vec) {
    std::cout << "{";
    for (const auto& i: vec) {
        std::cout << i << " ";
    }
    std::cout << "\n";
}

class SoundFile {

    private:

        SndfileHandle file;

        int channel_count;
        int sample_rate;
        sf_count_t frames;
        sf_count_t size = 0;
        const int format = SF_FORMAT_WAV | SF_FORMAT_FLOAT;

        //std::vector<std::vector<float>> channels;
        std::vector<float> samples;

        bool FileError() {
            return file.error();
        }

    public:

        SoundFile(const char* filePath) : 

            file(filePath, SFM_READ) {

                if (FileError()) {
                    std::cerr << file.strError() << '\n';
                    return;
                }

                channel_count = file.channels();
                sample_rate = file.samplerate();
                frames = file.frames();
                size = frames * channel_count;

                //channels.resize(channel_count);
                samples.resize(size);

                /*
                for (auto& vec: channels) {
                    vec.resize(frames);
                }
                */

                file.read(samples.data(), size);
                
                
                size = FindNextPowerOfTwo(size);
                samples.resize(FindNextPowerOfTwo(size));
                
                /*
                for (int i = 0; i < (frames * channel_count); ++i) {
                    channels[i % channel_count][std::floor(i / channel_count)] = samples[i];
                }
                */

        };

        SoundFile(const std::string& filePath) : SoundFile(filePath.c_str()) {};

        std::vector<float> get_samples() const {
            return samples;
        }

        int get_channel_count() const {
            return channel_count;
        }

        int get_sample_rate() const {
            return sample_rate;
        }

        sf_count_t get_frames() const {
            return frames;
        }

        sf_count_t get_size() const {
            return size;
        }

        /*
        void print_channels() {
            
            for (int i = 0; i < channel_count; ++i) {
                for (size_t g = 0; g < channels[i].size(); ++g) {
                    std::cout << channels[i][g] << ", ";
                }
                std::cout << '\n';
            }
            
            return;
        
        }
        
        std::vector<float> get_combined_channels() const {
            
            std::vector<float> combined_channels(frames * channel_count);
            
            for (int i = 0; i < channel_count; ++i) {
                for (sf_count_t g = 0; g < frames; ++g) {
                    combined_channels[i + (g * channel_count)] = channels[i][g];
                }
            }
            
            return combined_channels;
            
        }
    
        */

        void write_to_file(const char* fname) {
            
            SndfileHandle wfile(fname, SFM_WRITE, format, channel_count, sample_rate);

            if (wfile) {
                wfile.write(samples.data(), size);
            } else {
                std::cerr << "Failed to write file." << std::endl;

            }

            return;

        }

        void update_samples(const std::vector<float>& new_samples) {

            if (new_samples.size() == size) {
                samples = new_samples;
            }

            return;

        }

        void plot_channels() {
            
            std::vector<std::vector<float>> channels(channel_count, std::vector<float>(frames));
            for (int i = 0; i < (frames * channel_count); ++i) {
                channels[i % channel_count][std::floor(i / channel_count)] = samples[i];
            }

            plt::figure();
            for (int i = 0; i < channel_count; ++i) {
                plt::plot(channels[i]);
            }

            return;

        }

        void plot_samples() {

            plt::figure();
            plt::plot(samples);

            return;

        }

        void show() {

            plt::show();
            return;

        }

        ~SoundFile() = default;

};



int main(int argc, char** argv) {
 
    SoundFile file("../materials/sample.wav");

    file.plot_samples();


    { // plotting complex numbers
        
        std::vector<float> samples = file.get_samples();
        std::cout << samples.size() << '\n';
        std::vector<std::complex<float>> FFTData = FFTHelper(samples);
        std::cout << FFTData.size() << '\n';

        float sr = file.get_sample_rate();
        int N = FFTData.size();

        std::vector<float> Frequencies;
        std::vector<float> Magnitudes;

        for (int i = 0; i < N / 2; ++i) {

            float freq = static_cast<float>(i) * sr / N;

            if ( (freq >= 1500.0f) && (freq <= 2000.0f) ){
                
                FFTData[i] = 0.0f;

                if (i > 0) {
                    FFTData[N - i] = 0.0f;
                }

            }

            Frequencies.push_back(freq);
            Magnitudes.push_back(std::abs(FFTData[i]));
        }
        
        {    
            plt::figure_size(1200, 600);
            plt::plot(Frequencies, Magnitudes, "b-");
            plt::xlabel("Frequency (Hz)");
            plt::ylabel("Magnitude");
            plt::title("Sound Frequency Spectrum (C++)");
            plt::grid(true);
            plt::show();
        }
            
        std::vector<float> InverseFFTData = InverseFFTHelper(FFTData);
        std::cout << InverseFFTData.size() << '\n';
        file.update_samples(InverseFFTData);

        file.plot_samples();
        file.show();

        file.write_to_file("../materials/created.wav");
    
    }


    return 0;

}
