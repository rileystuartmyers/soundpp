#include <iostream>
#include <vector>
#include <cmath>

#include <sndfile.hh>
#include "fourier.h"


#include "../include/matplotlibcpp.h"
namespace plt = matplotlibcpp;


template<typename T>
void printline(T line) {
    std::cout << line << '\n';
};

class SoundFile {

    private:

        SndfileHandle file;

        int channel_count;
        int sample_rate;
        sf_count_t frames;
        sf_count_t size = 0;
        const int format = SF_FORMAT_WAV | SF_FORMAT_FLOAT;

        std::vector<std::vector<float>> channels;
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

                channels.resize(channel_count);
                samples.resize(size);

                for (auto& vec: channels) {
                    vec.resize(frames);
                }

                file.read(samples.data(), size);
                
                for (int i = 0; i < (frames * channel_count); ++i) {
                    channels[i % channel_count][std::floor(i / channel_count)] = samples[i];
                }

        };

        SoundFile(const std::string& filePath) : SoundFile(filePath.c_str()) {};


        int get_channel_count() const {
            return channel_count;
        }

        int get_sample_rate() const {
            return sample_rate;
        }

        sf_count_t get_frames() const {
            return frames;
        }

        long long int get_size() const {
            return size;
        }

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

        void alter_all_channels(float offset) {

            for (int i = 0; i < channel_count; ++i) {
                for (sf_count_t g = 0; g < frames; ++g) {
                    channels[i][g] += offset;
                }
            }

            return;

        }

        void write_to_file(const char* fname) {
            
            SndfileHandle wfile(fname, SFM_WRITE, format, channel_count, sample_rate);

            std::vector<float> combined_channels = get_combined_channels();

            if (wfile) {
                wfile.write(combined_channels.data(), size);
            } else {
                std::cerr << "Failed to write file." << std::endl;

            }

            return;

        }

        void plot_channels() {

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

    file.plot_channels();
    //file.alter_all_channels(0.45);
    file.plot_channels();

    file.show();

    file.write_to_file("../materials/created.wav");


    std::vector<float> P1 = {0.000, 0.643, 0.985, 0.866, 0.342, -0.342, -0.866, -0.985, -0.643, 0.000};
    std::vector<std::complex<float>> Xk = DFT(P1);
    
    std::vector<float> P2 = InverseDFT(Xk);

    for (const auto& num: P2) {
        printf("%f, ", num);
    }

    return 0;

}
