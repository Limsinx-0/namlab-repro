// 图像读入与sRGB->Lab转换
#pragma once

#include <cstddef>
#include <vector>

// OpenCV 4.x（图像编解码），使用前需装前置库：
// sudo apt install libopencv-dev
// 编译：$(pkg-config --cflags --libs opencv4)
#include <opencv2/core.hpp>
#include <opencv2/imgcodecs.hpp>

#include "rgb2lab.h"

namespace image{
    // lab索引约定：(y*W+x)*3+{0,1,2}={L,a,b}，即行优先
    struct Loaded{
        int W=0;
        int H=0;
        cv::Mat bgr; // part2计算WLD纹理时使用
        std::vector<float> lab;
    };
    inline bool loadLab(const char *path,Loaded &out,color::WhitePoint wp=color::D50){
        out.W=0;
        out.H=0;
        out.lab.clear();
        out.bgr.release();
        
        out.bgr=cv::imread(path,cv::IMREAD_COLOR); // 与官方NAM.cpp的裸imread同一默认
        if(out.bgr.empty() || out.bgr.channels()!=3) return false;

        out.H=out.bgr.rows;
        out.W=out.bgr.cols;
        out.lab.assign((std::size_t)out.W*out.H*3,0.f);

        for(int y=0;y<out.H;y++){
            for(int x=0;x<out.W;x++){
                const cv::Vec3b &p=out.bgr.at<cv::Vec3b>(y,x);
                const color::Lab v = color::rgb2lab(p[2],p[1],p[0],wp); // 官方imread给的是BGR顺序
                float *q=out.lab.data()+((std::size_t)y*out.W+x)*3;
                q[0]=v.L;
                q[1]=v.a;
                q[2]=v.b;
            }
        }
        return true;
    }
} // namespace image