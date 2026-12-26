#pragma once
#include "Space.h"
struct Scene {
    static constexpr int count=7;
    inline static constexpr const char* names[]={"Wire","Wind","Ice","Tower","Bloom","Grid","Horizon"};
    inline static constexpr std::array<double,count> defaults={.82,.64,.31,.57,.8,.24,.77};
    Space sky;
    double gust=0,air=0,vibration=0,ice=0;
    void step(double t,double fs,const auto& p,double n) {
        gust=p[1]*(.58+.22*std::sin(.47*t)+.18*std::sin(.78*t+.72));
        air+=(n-air)*1700/fs;
        vibration+=tau*(.24+.24*gust)/fs;
        if(n< -1+(1+4*gust)/fs) ice=1;
        ice-=ice*13/fs;
    }
    void voice(const auto& v,const auto& p,double,double,double& l,double& r) {
        double sway=std::sin(vibration+v.drift*3);
        double a=v.phase+.86*gust*sway,b=v.companion;
        double mode=1+gust*(6-3*p[2])+.33*v.drift;
        double song=0;
        // Transfer excitation continuously between neighbouring wire modes.
        for(int i=1;i<=8;i++) {
            double weight=std::max(0.,1.22-std::abs(i-mode));
            if(weight>0) song+=weight*weight*std::sin(i*a+.41*std::sin(b));
        }
        double x=v.amp*p[0]*(.26*std::sin(b)+(.16+.48*gust)*song);
        double y=v.amp*p[3]*(.18*std::sin(a*2)+.13*std::sin(b*3))*gust;
        double pan=v.pan+.31*sway;
        l+=x*(1-pan)+y*(1+pan);r+=x*(1+pan)+y*(1-pan);
    }
    void environment(const auto& p,double,double t,double,double n,double,double& l,double& r,double env) {
        double x=p[5]*(.24*std::sin(50*tau*t)+.12*std::sin(100*tau*t));
        double snow=p[2]*ice*(.19*n+.16*std::sin(tau*1940*t));
        l+=env*(x+snow+air*gust*.34);r+=env*(x+snow*.4+air*gust*.56);
    }
    void space(double& l,double& r,double fs,const auto& p) {sky.run(l,r,fs,p[6],.48,.84);}
};
