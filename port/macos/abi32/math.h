#pragma once
#ifdef __cplusplus
extern "C" {
#endif
double sin(double); double cos(double); double tan(double); double asin(double); double acos(double);
double atan(double); double atan2(double, double); double sqrt(double); double fabs(double); double pow(double, double);
double exp(double); double log(double); double log10(double); double floor(double); double ceil(double);
double fmod(double, double); double ldexp(double, int); double frexp(double, int*); double modf(double, double*);
double sinh(double); double cosh(double); double tanh(double); double hypot(double, double); double _hypot(double, double);
float sinf(float); float cosf(float); float tanf(float); float sqrtf(float); float fabsf(float); float atan2f(float, float);
float asinf(float); float acosf(float); float atanf(float); float powf(float, float); float floorf(float); float ceilf(float);
float fmodf(float, float); float expf(float); float logf(float);
int _finite(double); int _isnan(double); long _ftol(double);
#ifdef __cplusplus
}
inline float sin(float x) { return sinf(x); }
inline float cos(float x) { return cosf(x); }
inline float tan(float x) { return tanf(x); }
inline float sqrt(float x) { return sqrtf(x); }
inline float fabs(float x) { return fabsf(x); }
inline float atan2(float y, float x) { return atan2f(y, x); }
inline float asin(float x) { return asinf(x); }
inline float acos(float x) { return acosf(x); }
inline float atan(float x) { return atanf(x); }
inline float pow(float x, float y) { return powf(x, y); }
inline float floor(float x) { return floorf(x); }
inline float ceil(float x) { return ceilf(x); }
inline float fmod(float x, float y) { return fmodf(x, y); }
inline float exp(float x) { return expf(x); }
inline float log(float x) { return logf(x); }
inline float abs(float x) { return fabsf(x); }
inline double abs(double x) { return fabs(x); }
#endif
#ifdef __cplusplus
extern "C" {
#endif
float log10f(float);
#ifdef __cplusplus
}
#endif
