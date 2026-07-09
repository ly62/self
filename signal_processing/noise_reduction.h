#pragma once
#include <vector>
#include <cmath>

namespace signal_processing {

    // 基础降噪：用前0.5秒静音作为噪声样本
    inline std::vector<float> reduce_noise(const std::vector<float>& audio, int sr, float noise_duration = 0.5f) {
        size_t noise_samples = static_cast<size_t>(noise_duration * sr);
        if (noise_samples > audio.size()) noise_samples = audio.size() / 2;

        // 计算噪声RMS
        float noise_rms = 0.0f;
        for (size_t i = 0; i < noise_samples; ++i) {
            noise_rms += audio[i] * audio[i];
        }
        noise_rms = std::sqrt(noise_rms / noise_samples);

        // 动态阈值（噪声RMS的1.5倍）
        float threshold = 1.5f * noise_rms;
        std::vector<float> cleaned = audio;

        // 门限降噪：低于阈值的样本置零
        for (auto& sample : cleaned) {
            if (std::abs(sample) < threshold) sample = 0.0f;
        }
        return cleaned;
    }

} // namespace signal_processing