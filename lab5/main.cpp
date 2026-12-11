#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "CycleTimer.h"

extern void mandelbrotSerial(float x0,float y0,float x1,float y1,
    int w,int h,int startRow,int numRows,int maxIter,int out[]);
extern void mandelbrotThread(int n,const char* mode,
    float x0,float y0,float x1,float y1,int w,int h,int maxIter,int out[]);
extern void writePPMImage(int* d,int w,int h,const char* f,int maxIter);

static void scaleAndShift(float& x0,float& x1,float& y0,float& y1,
    float s,float sx,float sy){x0*=s;x1*=s;y0*=s;y1*=s;x0+=sx;x1+=sx;y0+=sy;y1+=sy;}

static bool verifyResult(int* gold,int* res,int w,int h){
    for(int i=0;i<h*w;i++) if(gold[i]!=res[i]) return false;
    return true;
}

int main(int argc,char** argv){
    const int width=1600,height=1200,maxIter=256;
    int numThreads=2, view=1;
    const char* mode="rr";
    float x0=-2,x1=1,y0=-1,y1=1;
    for(int i=1;i<argc;i++){
        if((!strcmp(argv[i],"-t")||!strcmp(argv[i],"--threads"))&&i+1<argc) numThreads=atoi(argv[++i]);
        else if((!strcmp(argv[i],"-v")||!strcmp(argv[i],"--view"))&&i+1<argc) view=atoi(argv[++i]);
        else if((!strcmp(argv[i],"-m")||!strcmp(argv[i],"--mode"))&&i+1<argc) mode=argv[++i];
        else { printf("Usage: %s [-t N] [-v 1|2] [-m two|block|rr]\n",argv[0]); return 1; }
    }
    if(view==2){ scaleAndShift(x0,x1,y0,y1,0.015f,-0.986f,0.30f); }

    int* oS=new int[width*height];
    int* oT=new int[width*height];
    double minS=1e30;
    for(int i=0;i<7;i++){ memset(oS,0,width*height*sizeof(int));
        double a=CycleTimer::currentSeconds();
        mandelbrotSerial(x0,y0,x1,y1,width,height,0,height,maxIter,oS);
        minS=std::min(minS,CycleTimer::currentSeconds()-a); }
    printf("[mandelbrot serial]:\t\t[%.3f] ms\n",minS*1000);
    writePPMImage(oS,width,height,"mandelbrot-serial.ppm",maxIter);

    double minT=1e30;
    for(int i=0;i<7;i++){ memset(oT,0,width*height*sizeof(int));
        double a=CycleTimer::currentSeconds();
        mandelbrotThread(numThreads,mode,x0,y0,x1,y1,width,height,maxIter,oT);
        minT=std::min(minT,CycleTimer::currentSeconds()-a); }
    printf("[mandelbrot thread]:\t\t[%.3f] ms\n",minT*1000);
    writePPMImage(oT,width,height,"mandelbrot-thread.ppm",maxIter);

    if(!verifyResult(oS,oT,width,height)){ printf("VERIFY FAIL\n"); return 1; }
    printf("\t\t\t\t(%.2fx speedup from %d threads, mode=%s, view=%d)\n",
        minS/minT,numThreads,mode,view);
    delete[] oS; delete[] oT;
    return 0;
}
