#include <chrono>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>

#include "load_image.h"
#include "partition.h"

int main(int argc,char **argv){
    if(argc<2){
        std::cout << "用法: ./part1 <图片> [K=2.0] [输出目录=.]\n";
        return 1;
    }
    const char *path=argv[1];
    const float K=argc>2 ? (float)std::atof(argv[2]) : 2.0f;
    // 默认2.0，取自官方run_demo.cpp的param["k"]
    // 要改就传第2个参数，例：./part1 1.jpg 2.5
    if(argc>2 && !(K>0.0f)){
        std::cout << "K必须为正数,实际输入:" << argv[2] << "，请修改\n";
        return 1;
    }
    const char *outdir=argc>3 ? argv[3] : ".";

    image::Loaded pic;
    if(!image::loadLab(path,pic)){
        std::cout << "读图错误：" << path << '\n';
        return 1;
    }

    // 计时程序
    const auto t0=std::chrono::steady_clock::now();
    const auto blocks=part1::partition(pic.lab, pic.W,pic.H,K);
    const auto t1=std::chrono::steady_clock::now();
    const double ms=std::chrono::duration<double,std::milli>(t1-t0).count();
    
    long long area=0;
    for(const auto &b : blocks){
        area+=(long long)(b.x2-b.x1+1)*(b.y2-b.y1+1);
    }
    const long long expect=(long long)pic.W*pic.H;

    std::cout << "image=" << pic.W << 'x' << pic.H
        << " K=" << std::fixed << std::setprecision(2) << K
        << " blocks=" << blocks.size()
        << " area=" << area << '/' << expect
        << ' ' << (area == expect ? "OK" : "BAD")
        << "  partition=" << std::setprecision(1) << ms << " ms\n";

    const std::string out=std::string(outdir)+"/blocks.txt";
    std::ofstream f(out);
    if(!f){
        std::cout << "写 " << out << " 失败\n";
        return 1;
    }
    // 头部: H W N；每行: x1 y1 x2 y2
    f << pic.H << ' ' << pic.W << ' ' << blocks.size() << '\n';
    for(const auto &b : blocks){
        f << b.x1 << ' ' << b.y1 << ' ' << b.x2 << ' ' << b.y2 << '\n';
    }
    return area==expect ? 0 : 2;
}