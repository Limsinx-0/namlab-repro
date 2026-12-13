#pragma once
#include <vector>
#include <cstdint>
#include <cstddef>

namespace part1{
    struct BlockRect{
        int x1,y1,x2,y2;
    };

    // 判断正方形能否从边长s扩到s+1
    // 此函数使用前提为y0+s<H且x0+s<W，本函数不判界，需要保证使用时提供正确的范围
    // 只检查新增的一圈，内部不重检，单次代价为O(s)，总代价见partition
    inline bool fits(const float *lab,int W,const uint8_t *mark,int x0,int y0,int s,float K){
        const float K2=K*K;
        auto d2=[&](int xa,int ya,int xb,int yb) -> float{
            const float *p=lab+((std::size_t)ya*W+xa)*3;
            const float *q=lab+((std::size_t)yb*W+xb)*3;
            const float dl=p[0]-q[0];
            const float da=p[1]-q[1];
            const float db=p[2]-q[2];
            return dl*dl+da*da+db*db;
        };

        // 判断角点是否已经被占用
        if(mark[(std::size_t)(y0+s)*W+(x0+s)]) return false;

        // 检查新右列，判断占用和距离
        // 每像素需与「左邻（块内）」和「下邻（块内/角点）」都<K
        for(int y=y0;y<y0+s;y++){
            if(mark[(std::size_t)y*W+(x0+s)]) return false;
            if(!(d2(x0+s,y,x0+s-1,y)<K2)) return false;
            if(!(d2(x0+s,y,x0+s,y+1)<K2)) return false;
        }

        // 检查新下行，判断占用和距离
        // 每像素需与「上邻（块内）」和「右邻（块内/角点）」都<K
        for(int x=x0;x<x0+s;x++){
            if(mark[(std::size_t)(y0+s)*W+x]) return false;
            if(!(d2(x,y0+s,x,y0+s-1)<K2)) return false;
            if(!(d2(x,y0+s,x+1,y0+s)<K2)) return false;
        }

        return true;
    }

    // 极大同质正方形贪心平铺
    // 总代价为O(W·H),每块长到边长S的检查量约为Σ(2s+1)=O(S²)=O(块面积)，
    // 且块之间互不重叠，因此块面积之和恰为W·H
    inline std::vector<BlockRect> partition(const std::vector<float> &lab,int W,int H,float K){
        std::vector<BlockRect> blocks;
        std::vector<uint8_t> mark((std::size_t)W*H,0);
        
        for(int y0=0;y0<H;y0++){
            for(int x0=0;x0<W;x0++){
                if(mark[(std::size_t)y0*W+x0]) continue; // 新块的种子必须是其左上角，若已被覆盖则跳过
                int s=1;
                while(y0+s<H && x0+s<W){
                    if(!fits(lab.data(),W,mark.data(),x0,y0,s,K)) break;
                    s++;
                }
                for(int y=y0;y<y0+s;y++){
                    for(int x=x0;x<x0+s;x++){
                        mark[(std::size_t)y*W+x]=1;
                    }
                }
                blocks.push_back({x0,y0,x0+s-1,y0+s-1});
            }
        }

        return blocks;
    }
} // namespace part1