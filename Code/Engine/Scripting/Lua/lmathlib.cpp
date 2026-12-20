#include "Scripting/ScriptStack.h"

#define RADIANS_PER_DEGREE (0.01745329251994329577)

extern "C" {
extern const double radPerDeg;

double luaL_checknumber(ScriptState*, int);
int luaL_checkinteger(ScriptState*, int);
void lua_pushnumber(ScriptState*, double);
void lua_pushinteger(ScriptState*, int);
int lua_gettop(ScriptState*);

double fabs(double);
double sin(double);
double sinh(double);
double asin(double);
double cos(double);
double cosh(double);
double acos(double);
double tan(double);
double tanh(double);
double atan(double);
double atan2(double, double);
double ceil(double);
double floor(double);
double fmod(double, double);
double modf(double, double*);
double sqrt(double);
double pow(double, double);
double log(double);
double log10(double);
double exp(double);
double frexp(double, int*);
double ldexp(double, int);

#ifdef RANGE_LmathCore
#pragma dont_inline on
int math_abs(ScriptState* L) {
    lua_pushnumber(L, fabs(luaL_checknumber(L, 1)));
    return 1;
}

int math_sin(ScriptState* L) {
    lua_pushnumber(L, sin(luaL_checknumber(L, 1)));
    return 1;
}

int math_sinh(ScriptState* L) {
    lua_pushnumber(L, sinh(luaL_checknumber(L, 1)));
    return 1;
}

int math_asin(ScriptState* L) {
    lua_pushnumber(L, asin(luaL_checknumber(L, 1)));
    return 1;
}

int math_cos(ScriptState* L) {
    lua_pushnumber(L, cos(luaL_checknumber(L, 1)));
    return 1;
}

int math_cosh(ScriptState* L) {
    lua_pushnumber(L, cosh(luaL_checknumber(L, 1)));
    return 1;
}

int math_acos(ScriptState* L) {
    lua_pushnumber(L, acos(luaL_checknumber(L, 1)));
    return 1;
}

int math_tan(ScriptState* L) {
    lua_pushnumber(L, tan(luaL_checknumber(L, 1)));
    return 1;
}

int math_tanh(ScriptState* L) {
    lua_pushnumber(L, tanh(luaL_checknumber(L, 1)));
    return 1;
}

int math_atan2(ScriptState* L) {
    lua_pushnumber(L, atan2(luaL_checknumber(L, 1), luaL_checknumber(L, 2)));
    return 1;
}

int math_ceil(ScriptState* L) {
    lua_pushnumber(L, ceil(luaL_checknumber(L, 1)));
    return 1;
}

int math_floor(ScriptState* L) {
    lua_pushnumber(L, floor(luaL_checknumber(L, 1)));
    return 1;
}

int math_fmod(ScriptState* L) {
    lua_pushnumber(L, fmod(luaL_checknumber(L, 1), luaL_checknumber(L, 2)));
    return 1;
}

int math_modf(ScriptState* L) {
    double ip;
    double fp = modf(luaL_checknumber(L, 1), &ip);
    lua_pushnumber(L, ip);
    lua_pushnumber(L, fp);
    return 2;
}

int math_sqrt(ScriptState* L) {
    lua_pushnumber(L, sqrt(luaL_checknumber(L, 1)));
    return 1;
}

int math_pow(ScriptState* L) {
    lua_pushnumber(L, pow(luaL_checknumber(L, 1), luaL_checknumber(L, 2)));
    return 1;
}

int math_log(ScriptState* L) {
    lua_pushnumber(L, log(luaL_checknumber(L, 1)));
    return 1;
}

int math_log10(ScriptState* L) {
    lua_pushnumber(L, log10(luaL_checknumber(L, 1)));
    return 1;
}

int math_exp(ScriptState* L) {
    lua_pushnumber(L, exp(luaL_checknumber(L, 1)));
    return 1;
}

int math_deg(ScriptState* L) {
    lua_pushnumber(L, luaL_checknumber(L, 1) / radPerDeg);
    return 1;
}

int math_rad(ScriptState* L) {
    lua_pushnumber(L, luaL_checknumber(L, 1) * radPerDeg);
    return 1;
}

int math_frexp(ScriptState* L) {
    int e;
    lua_pushnumber(L, frexp(luaL_checknumber(L, 1), &e));
    lua_pushinteger(L, e);
    return 2;
}

int math_ldexp(ScriptState* L) {
    lua_pushnumber(L, ldexp(luaL_checknumber(L, 1), luaL_checkinteger(L, 2)));
    return 1;
}

int math_min(ScriptState* L) {
    int n = lua_gettop(L);
    double dmin = luaL_checknumber(L, 1);
    int i;
    for (i = 2; i <= n; i++) {
        double d = luaL_checknumber(L, i);
        if (d < dmin)
            dmin = d;
    }
    lua_pushnumber(L, dmin);
    return 1;
}

int math_max(ScriptState* L) {
    int n = lua_gettop(L);
    double dmax = luaL_checknumber(L, 1);
    int i;
    for (i = 2; i <= n; i++) {
        double d = luaL_checknumber(L, i);
        if (d > dmax)
            dmax = d;
    }
    lua_pushnumber(L, dmax);
    return 1;
}
#endif
}
