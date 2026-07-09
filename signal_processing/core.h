#pragma once
#include <vector>
#include <sndfile.hh>

namespace signal_processing {

    // 读取WAV文件（返回单声道音频数据和采样率）
    inline std::pair<std::vector<float>, int> load_audio(const char* file_path) {
        SndfileHandle file(file_path);
        if (file.error()) {
            std::cerr << "❌ 无法打开音频文件: " << file.strError() << "\n";
            return {{}, 0};
        }

        int sample_rate = file.samplerate();
        int channels = file.channels();
        int frames = file.frames();
        std::vector<float> mono_audio(frames);

        // 读取音频数据
        std::vector<float> buffer(frames * channels);
        file.readf(buffer.data(), frames);

        // 立体声转单声道
        if (channels == 2) {
            for (int i = 0; i < frames; ++i) {
                mono_audio[i] = (buffer[2*i] + buffer[2*i+1]) / 2.0f;
            }
        } else {
            mono_audio = buffer;
        }
        return {mono_audio, sample_rate};
    }

    // 保存WAV文件
    inline bool save_audio(const std::vector<float>& audio, int sr, const char* output_path) {
        SndfileHandle file(output_path, SFM_WRITE, SF_FORMAT_WAV | SF_FORMAT_PCM_16, 1, sr);
        if (file.error()) {
            std::cerr << "❌ 保存失败: " << file.strError() << "\n";
            return false;
        }
        file.writef(audio.data(), audio.size());
        return true;
    }

} // namespace signal_processing