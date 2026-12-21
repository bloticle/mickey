class NiStream;
void NiStreamLoadBinary(NiStream& kStream, float& fValue);
void NiStreamSaveBinary(NiStream& kStream, float& fValue);

class NiPoint2 {
public:
    NiPoint2(float fX = 0.0f, float fY = 0.0f) : x(fX), y(fY) {}
    float x, y;
    static const NiPoint2 ZERO;
    static const NiPoint2 UNIT_X;
    static const NiPoint2 UNIT_Y;
    void LoadBinary(NiStream& stream);
    void SaveBinary(NiStream& stream);
};

const NiPoint2 NiPoint2::ZERO(0.0f, 0.0f);
const NiPoint2 NiPoint2::UNIT_X(1.0f, 0.0f);
const NiPoint2 NiPoint2::UNIT_Y(0.0f, 1.0f);

void NiPoint2::LoadBinary(NiStream& stream)
{
    NiStreamLoadBinary(stream, x);
    NiStreamLoadBinary(stream, y);
}

void NiPoint2::SaveBinary(NiStream& stream)
{
    NiStreamSaveBinary(stream, x);
    NiStreamSaveBinary(stream, y);
}
