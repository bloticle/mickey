// Call variadic LogFn(...) if GlobalFlag byte (SDA21) is zero.

extern "C" {
extern unsigned char GlobalFlag;
void LogFn(const char* fmt, ...);

void LogIfFlagZero(const char* fmt)
{
    if (GlobalFlag == 0) {
        LogFn(fmt);
    }
}
}
