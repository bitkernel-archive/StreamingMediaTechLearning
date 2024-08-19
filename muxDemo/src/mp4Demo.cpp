#include <iostream>
extern "C" {
    #include <libavformat/avformat.h>
    #include <libavcodec/avcodec.h>
}

void printMetadata(const char* filename) {
    av_register_all(); // 注册所有的文件格式和编解码器

    AVFormatContext* formatContext = nullptr;
    if (avformat_open_input(&formatContext, filename, nullptr, nullptr) < 0) {
        std::cerr << "无法打开文件: " << filename << std::endl;
        return;
    }

    if (avformat_find_stream_info(formatContext, nullptr) < 0) {
        std::cerr << "无法获取流信息" << std::endl;
        avformat_close_input(&formatContext);
        return;
    }

    // 打印基本信息
    std::cout << "文件: " << filename << std::endl;
    std::cout << "时长: " << formatContext->duration / AV_TIME_BASE << " 秒" << std::endl;

    for (unsigned int i = 0; i < formatContext->nb_streams; i++) {
        AVStream* stream = formatContext->streams[i];
        AVCodecParameters* codecParams = stream->codecpar;

        if (codecParams->codec_type == AVMEDIA_TYPE_VIDEO) {
            std::cout << "视频流:" << std::endl;
            std::cout << "  编码器: " << avcodec_get_name(codecParams->codec_id) << std::endl;
            std::cout << "  分辨率: " << codecParams->width << "x" << codecParams->height << std::endl;
            std::cout << "  码率: " << codecParams->bit_rate << " bps" << std::endl;

            // 获取关键帧位置
            std::cout << "  关键帧位置: ";
            for (int j = 0; j < stream->nb_index_entries; j++) {
                if (stream->index_entries[j].flags & AVINDEX_KEYFRAME) {
                    std::cout << stream->index_entries[j].pos << " ";
                }
            }
            std::cout << std::endl;
        } else if (codecParams->codec_type == AVMEDIA_TYPE_AUDIO) {
            std::cout << "音频流:" << std::endl;
            std::cout << "  编码器: " << avcodec_get_name(codecParams->codec_id) << std::endl;
            std::cout << "  采样率: " << codecParams->sample_rate << " Hz" << std::endl;
            std::cout << "  声道数: " << codecParams->channels << std::endl;
        }
    }

    avformat_close_input(&formatContext);
}

void mp4Demo() {
    printMetadata("../muxDemo/data/oceans.mp4");
}