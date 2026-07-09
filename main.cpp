#include <iostream>
#include "signal_processing/core.h"
#include "signal_processing/noise_reduction.h"
#include "effects/echo.h"  // 新增头文件

int main() {
    // 1. 读取原始音频
    auto [audio, sr] = signal_processing::load_audio("input.wav");
    if (audio.empty()) return 1;

    // 2. 应用基础降噪
    auto cleaned = signal_processing::reduce_noise(audio, sr);

    // 3. 保存处理结果
    signal_processing::save_audio(cleaned, sr, "output_clean.wav");
    std::cout << "✅ 基础降噪完成！输出: output_clean.wav\n";

    // 4. 添加回声效果（新功能！）
    auto echo_audio = effects::add_echo(cleaned, sr, 500, 0.7f);
    signal_processing::save_audio(echo_audio, sr, "output_echo.wav");
    std::cout << "✅ 回声效果添加完成！输出: output_echo.wav\n";

    return 0;
}