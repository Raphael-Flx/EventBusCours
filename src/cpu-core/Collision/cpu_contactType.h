#pragma once



namespace cpu {

    enum class ContactType
    {
        FaceA,
        FaceB,
        Edge,
        POINT
    };
    struct Contact
    {
        float penetration;
        XMFLOAT3 normal;
        ContactType where;
        int indexA, indexB;

        XMFLOAT3 points[8];
        int count = 0;
    };
    struct AxisInfo {
        const XMFLOAT3& normal;
        const ContactType where;
        const int indexA = -1, indexB = -1;
    };

    struct Face {
        XMFLOAT3 normal;
        XMFLOAT3 center;
        XMFLOAT3 points[8];
    };

    struct Plane {
        XMFLOAT3 normal;
        float offset;
    };

}
