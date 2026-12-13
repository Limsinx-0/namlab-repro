#pragma once
#include <cmath>

namespace color{
    struct Lab{
        float L,a,b;
    };
    enum WhitePoint{
        D50=0,
        D65=1,
    };
    // 线性 RGB->XYZ 矩阵，行=X,Y,Z，列=r,g,b，即rgb2XYZ[白点][行][列]
    // D65：教科书sRGB矩阵
    // D50：上式左乘Bradford适配A(D65->D50)的融合结果即A·M_sRGB(D65)
    // 官方发布实现默认走D50（run_demo.cpp: param["lab"]=0→RGBToLabD50）
    // 故复现用D50，D65仅用于白点敏感性实验
    inline const double rgb2XYZ[2][3][3]={
        // [0] D50 
        {{0.4361,0.3851,0.1431},
        {0.2225045,0.7168786,0.0606169},
        {0.0139322,0.0971045,0.7141733}},

        // [1] D65
        {{0.412453,0.357580,0.180423},
        {0.212671,0.715160,0.072169},
        {0.019334,0.119193,0.950227}}
    };

    inline const double white[2][3]={
        {0.96419,1.0,0.82521}, // [0] D50
        {0.950456,1.0,1.088754} // [1] D65
    };
    
    static_assert(sizeof(rgb2XYZ)/sizeof(rgb2XYZ[0])==sizeof(white)/sizeof(white[0]),"rgb2XYZ与white的项数必须一致");

    struct SrgbDecodeLut{
        float v[256];
        // LUT
        SrgbDecodeLut(){
            for(int i=0;i<256;i++){
                float x=i/255.0f;
                v[i]=x>0.04045 ? (float)std::pow((x+0.055f)/1.055f,2.4f) : (float)(x/12.92);
            }
        }
    };
    inline const SrgbDecodeLut &lut(){
        static SrgbDecodeLut t;
        return t;
    }

    inline Lab rgb2lab(unsigned char R,unsigned char G,unsigned char B,WhitePoint wp=D50){
        const float *g=lut().v;
        const float rgb[3]={g[R],g[G],g[B]};
        const auto &M=rgb2XYZ[wp];
        const double *W=white[wp];

        float XYZ[3];
        for(int i=0;i<3;i++){
            double acc=0;
            for(int j=0;j<3;j++) acc+=M[i][j]*(double)rgb[j];
            const float t=(float)acc;
            XYZ[i]=(float)(t/W[i]);
        }
        
        // 取自CIE 1976 f(t)
        const float FX=XYZ[0]>0.008856f ? (float)std::pow(XYZ[0],1.0f/3.0f) : 7.787f*XYZ[0]+0.137931f;
        const float FY=XYZ[1]>0.008856f ? (float)std::pow(XYZ[1],1.0f/3.0f) : 7.787f*XYZ[1]+0.137931f;
        const float FZ=XYZ[2]>0.008856f ? (float)std::pow(XYZ[2],1.0f/3.0f) : 7.787f*XYZ[2]+0.137931f;
        
        return Lab{
            XYZ[1]>0.008856f ? 116.0f*FY-16.0f : 903.3f*XYZ[1],
            500.0f*(FX-FY),
            200.0f*(FY-FZ)
        };
    }
} // namespace color