#include "pch.h"
#include "cpu_global.h"
#include "../cpu-core.h"
#include <cfloat>
#include <iosfwd>
#include <optional>

namespace cpu
{

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void Initialize()
{
	CoInitializeEx(nullptr, COINIT_MULTITHREADED);
	cpu_window::Initialize();
	cpuInput.Initialize();
	cpuAudio.Initialize();
}

void Uninitialize()
{
	cpuAudio.Uninitialize();
	cpuInput.Uninitialize();
	cpu_window::Uninitialize();
	cpu_img32::Free();
	CoUninitialize();
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

ui32 SwapRB(ui32 color)
{
	return (color & 0xFF00FF00u) | ((color & 0x000000FFu) << 16) | ((color & 0x00FF0000u) >> 16);
}

ui32 ToRGB(XMFLOAT3& color)
{
	return CPU_RGBX(Clamp((int)(color.x*255.0f), 0, 255), Clamp((int)(color.y*255.0f), 0, 255), Clamp((int)(color.z*255.0f), 0, 255));
}

ui32 ToRGB(float r, float g, float b)
{
	return CPU_RGBX(Clamp((int)(r*255.0f), 0, 255), Clamp((int)(g*255.0f), 0, 255), Clamp((int)(b*255.0f), 0, 255));
}

ui32 ToRGB(int r, int g, int b)
{
	return CPU_RGBX(Clamp(r, 0, 255), Clamp(g, 0, 255), Clamp(b, 0, 255));
}

ui32 ToBGR(XMFLOAT3& color)
{
	return CPU_RGBX(Clamp((int)(color.z*255.0f), 0, 255), Clamp((int)(color.y*255.0f), 0, 255), Clamp((int)(color.x*255.0f), 0, 255));
}

ui32 ToBGR(float r, float g, float b)
{
	return CPU_RGBX(Clamp((int)(b*255.0f), 0, 255), Clamp((int)(g*255.0f), 0, 255), Clamp((int)(r*255.0f), 0, 255));
}

XMFLOAT3 ToColor(int r, int g, int b)
{
	XMFLOAT3 color;
	color.x = Clamp(r, 0, 255)/255.0f;
	color.y = Clamp(g, 0, 255)/255.0f;
	color.z = Clamp(b, 0, 255)/255.0f;
	return color;
}

XMFLOAT3 ToColorFromRGB(ui32 rgb)
{
	XMFLOAT3 color;
	color.x = (rgb & 0xFF)/255.0f;
	color.y = ((rgb>>8) & 0xFF)/255.0f;
	color.z = ((rgb>>16) & 0xFF)/255.0f;
	return color;
}

XMFLOAT3 ToColorFromBGR(ui32 bgr)
{
	XMFLOAT3 color;
	color.x = ((bgr>>16) & 0xFF)/255.0f;
	color.y = ((bgr>>8) & 0xFF)/255.0f;
	color.z = (bgr & 0xFF)/255.0f;
	return color;
}

float Lerp(float a, float b, float s)
{
	return a + (b-a) * s;
}

void Lerp(float& out, float a, float b, float s)
{
	out = a + (b-a) * s;
}

void Lerp(XMFLOAT2& out, const XMFLOAT2& a, const XMFLOAT2& b, float t)
{
	out.x = Lerp(a.x, b.x, t);
	out.y = Lerp(a.y, b.y, t);
}

void Lerp(XMFLOAT3& out, const XMFLOAT3& a, const XMFLOAT3& b, float t)
{
	out.x = Lerp(a.x, b.x, t);
	out.y = Lerp(a.y, b.y, t);
	out.z = Lerp(a.z, b.z, t);
}

void Lerp(XMFLOAT4& out, const XMFLOAT4& a, const XMFLOAT4& b, float t)
{
	out.x = Lerp(a.x, b.x, t);
	out.y = Lerp(a.y, b.y, t);
	out.z = Lerp(a.z, b.z, t);
	out.w = Lerp(a.w, b.w, t);
}

ui32 LerpColor(ui32 c0, ui32 c1, float t)
{
	int r0 = (int)( c0        & 255);
	int g0 = (int)((c0 >>  8) & 255);
	int b0 = (int)((c0 >> 16) & 255);
	int r1 = (int)( c1        & 255);
	int g1 = (int)((c1 >>  8) & 255);
	int b1 = (int)((c1 >> 16) & 255);
	float it = 1.0f - t;
	int r = (int)(r0 * it + r1 * t);
	int g = (int)(g0 * it + g1 * t);
	int b = (int)(b0 * it + b1 * t);
	return (ui32)r | ((ui32)g << 8) | ((ui32)b << 16) | 0xFF000000;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

float Clamp(float v)
{
	if ( v<0.0f )
		return 0.0f;
	if ( v>1.0f )
		return 1.0f;
	return v;
}

float Clamp(float v, float min, float max)
{
	if ( v<min )
		return min;
	if ( v>max )
		return max;
	return v;
}

int Clamp(int v, int min, int max)
{
	if ( v<min )
		return min;
	if ( v>max )
		return max;
	return v;
}

int FloorToInt(float v)
{
	int i = (int)v;
	return (float)i>v ? i-1 : i;
}

int CeilToInt(float v)
{
	int i = (int)v;
	return (float)i<v ? i+1 : i;
}

int RoundToInt(float v)
{
	int i = (int)v;
	return v>=0.0f ? ((float)i+0.5f<=v ? i+1 : i) : ((float)i-0.5f>=v ? i-1 : i);
}

ui32 WangHash(ui32 x)
{
	x = (x ^ 61u) ^ (x >> 16);
	x *= 9u;
	x = x ^ (x >> 4);
	x *= 0x27d4eb2du;
	x = x ^ (x >> 15);
	return x;
}

float Rand01(ui32& seed)
{
	seed = WangHash(seed);
	return (seed & 0x00FFFFFF) / 16777216.0f;
}

float RandSigned(ui32& seed)
{
	return Rand01(seed)*2.0f - 1.0f;
}

void SeedRand()
{
	srand(timeGetTime());
}

void SeedRand(ui32 seed)
{
	srand(seed);
}

int Rand(int minInclusive, int maxInclusive)
{
	if ( minInclusive>=maxInclusive )
		return minInclusive;
	ui32 val = rand()%256;
	val |= (ui32)(rand()%256) << 8;
	val |= (ui32)(rand()%256) << 16;
	val |= (ui32)(rand()%256) << 24;
	ui64 range = (i64)maxInclusive - minInclusive + 1;
	return (int)((i64)minInclusive + val%range);
}

float Rand(float minInclusive, float maxInclusive)
{
	if ( minInclusive>=maxInclusive )
		return minInclusive;
	ui32 val = rand()%256;
	val |= (ui32)(rand()%256) << 8;
	val |= (ui32)(rand()%256) << 16;
	val |= (ui32)(rand()%256) << 24;
	double t = (double)val / 4294967295.0;
	return (float)(minInclusive + (maxInclusive-minInclusive)*t);
}

XMFLOAT3 Rand(XMFLOAT3 minInclusive, XMFLOAT3 maxInclusive) {

    double t1;
    double t2;
    double t3;
    XMFLOAT3 v;
    if (minInclusive.x >= maxInclusive.x) {
        v.x = minInclusive.x;
        t1 = 1.f;
    }
    else {
        ui32 val = rand() % 256;
        val |= (ui32)(rand() % 256) << 8;
        val |= (ui32)(rand() % 256) << 16;
        val |= (ui32)(rand() % 256) << 24;
        t1 = (double)val / 4294967295.0;
    }
    if (minInclusive.y >= maxInclusive.y) {
        v.y = minInclusive.y;
        t2 = 1.f;
    }
    else {
        ui32 val = rand() % 256;
        val |= (ui32)(rand() % 256) << 8;
        val |= (ui32)(rand() % 256) << 16;
        val |= (ui32)(rand() % 256) << 24;
        t2 = (double)val / 4294967295.0;
    }
    if (minInclusive.z >= maxInclusive.z) {
        v.z = minInclusive.z;
        t3 = 1.f;
    }
    else {
        ui32 val = rand() % 256;
        val |= (ui32)(rand() % 256) << 8;
        val |= (ui32)(rand() % 256) << 16;
        val |= (ui32)(rand() % 256) << 24;
        t3 = (double)val / 4294967295.0;
    }

    return{ (float)(minInclusive.x + (maxInclusive.x - minInclusive.x) * t1), (float)(minInclusive.y + (maxInclusive.y - minInclusive.y) * t2), (float)(minInclusive.z + (maxInclusive.z - minInclusive.z) * t3)
};

}


////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


bool RayAabb(cpu_ray& ray, cpu_aabb& box, XMFLOAT3* pOutHit, float* pOutT)
{
	// Si origine dans la box : premier point = origine (t=0)
	if ( box.Contains(ray.pos) )
	{
		if ( pOutHit )
			*pOutHit = ray.pos;
		if ( pOutT )
			*pOutT = 0.0f;
		return true;
	}

	// Slabs : on calcule l'intervalle [tmin, tmax] de recouvrement sur les 3 axes.
	float tmin = 0.0f;
	float tmax = FLT_MAX;

	auto slab = [&](float ro, float rd, float bmin, float bmax) -> bool
	{
		// Rayon parallèle à l’axe -> doit être dans le slab pour intersecter
		const float eps = 1e-12f;
		if ( fabsf(rd)<eps )
			return ro>=bmin && ro<=bmax;

		float inv = 1.0f / rd;
		float t1 = (bmin - ro) * inv;
		float t2 = (bmax - ro) * inv;
		if ( t1>t2 )
			std::swap(t1, t2);

		// Intersection d'intervalles
		tmin = t1>tmin ? t1 : tmin;
		tmax = t2<tmax ? t2 : tmax;
		return tmax>=tmin;
	};

	if ( slab(ray.pos.x, ray.dir.x, box.min.x, box.max.x)==false )
		return false;
	if ( slab(ray.pos.y, ray.dir.y, box.min.y, box.max.y)==false )
		return false;
	if ( slab(ray.pos.z, ray.dir.z, box.min.z, box.max.z)==false )
		return false;

	if ( pOutHit==nullptr && pOutT==nullptr )
		return true;

	// On veut le premier point avec t >= 0
	// Si tmin < 0, ça veut dire "entrée derrière", mais comme on a exclu le cas inside,
	// c'est rare; on clamp à 0 pour "premier contact forward".
	float t = tmin>=0.0f ? tmin : 0.0f;

	if ( pOutHit )
	{
		pOutHit->x = ray.pos.x + ray.dir.x * t;
		pOutHit->y = ray.pos.y + ray.dir.y * t;
		pOutHit->z = ray.pos.z + ray.dir.z * t;
	}

	if ( pOutT )
		*pOutT = t;
	return true;
}

// Retourne true si le rayon intersecte l'AABB.
// outTEnter = premier t d'entrée (>=0 si l'origine est dehors; 0 si l'origine est dedans)
// outTExit  = (optionnel) t de sortie.
bool RayAabb(cpu_ray& ray, cpu_aabb& box, float& outTEnter, float& outTExit)
{
	float tmin = 0.0f;
	float tmax = FLT_MAX;

	auto slab = [&](float ro, float rd, float bmin, float bmax) -> bool
	{
		const float eps = 1e-12f;
		if ( fabsf(rd)<eps )
		{
			// Parallèle à cet axe : il faut être dans le slab
			return ro>=bmin && ro<=bmax;
		}

		const float inv = 1.0f / rd;
		float t1 = (bmin - ro) * inv;
		float t2 = (bmax - ro) * inv;
		if ( t1>t2 )
			std::swap(t1, t2);

		tmin = t1>tmin ? t1 : tmin;
		tmax = t2<tmax ? t2 : tmax;

		return tmax>=tmin;
	};

	if ( slab(ray.pos.x, ray.dir.x, box.min.x, box.max.x)==false )
		return false;
	if ( slab(ray.pos.y, ray.dir.y, box.min.y, box.max.y)==false )
		return false;
	if ( slab(ray.pos.z, ray.dir.z, box.min.z, box.max.z)==false )
		return false;

	// Si la sortie est derrière, pas de hit "forward"
	if ( tmax<0.0f )
		return false;

	const float tEnter = tmin>=0.0f ? tmin : 0.0f;
	outTEnter = tEnter;
	outTExit = tmax;
	return true;
}

bool RayObb(cpu_ray& ray, cpu_obb& box, XMFLOAT3* pOutHit, float* pOutT)
{
	XMVECTOR C = XMLoadFloat3(&box.center);
	XMVECTOR U = XMLoadFloat3(&box.axis[0]);
	XMVECTOR V = XMLoadFloat3(&box.axis[1]);
	XMVECTOR W = XMLoadFloat3(&box.axis[2]);

	// U = XMVector3Normalize(U); V = XMVector3Normalize(V); W = XMVector3Normalize(W);

	XMVECTOR O  = XMLoadFloat3(&ray.pos);
	XMVECTOR D  = XMLoadFloat3(&ray.dir);
	XMVECTOR OC = XMVectorSubtract(O, C);

	// Projection du rayon dans l'espace local OBB
	float oX = XMVectorGetX(XMVector3Dot(OC, U));
	float oY = XMVectorGetX(XMVector3Dot(OC, V));
	float oZ = XMVectorGetX(XMVector3Dot(OC, W));
	float dX = XMVectorGetX(XMVector3Dot(D, U));
	float dY = XMVectorGetX(XMVector3Dot(D, V));
	float dZ = XMVectorGetX(XMVector3Dot(D, W));

	// Slab sur AABB local [-half.x,half.x] x [-half.y,half.y] x [-half.z,half.z]
	float tmin = 0.0f;
	float tmax = 1e30f;

	auto slab = [&](float o, float d, float e) -> bool
	{
		if ( fabsf(d)<CPU_EPSILON )
			return o>=-e && o<=e;

		float invD = 1.0f / d;
		float t1 = (-e - o) * invD;
		float t2 = ( e - o) * invD;
		if ( t1>t2 )
		{
			float tmp = t1;
			t1 = t2;
			t2 = tmp;
		}
		tmin = std::max(tmin, t1);
		tmax = std::min(tmax, t2);
		return (tmin <= tmax);
	};

	if ( slab(oX, dX, box.half.x)==false )
		return false;
	if ( slab(oY, dY, box.half.y)==false )
		return false;
	if ( slab(oZ, dZ, box.half.z)==false )
		return false;
	if ( tmax<0.0f )
		return false;

	float tHit = tmin>=0.0f ? tmin : 0.0f;
	if ( pOutHit )
	{
		XMVECTOR P = XMVectorAdd(O, XMVectorScale(D, tHit));
		XMStoreFloat3(pOutHit, P);
	}
	if ( pOutT )
		*pOutT = tHit;

	return true;
}

bool RaySphere(cpu_ray& ray, XMFLOAT3& center, float radius, XMFLOAT3& outHit, float* pOutT)
{
	// On résout ||(ro + t rd) - C||^2 = r^2
	// a t^2 + 2b t + c = 0, avec:
	// a = dot(rd, rd)
	// b = dot(oc, rd) où oc = ro - C
	// c = dot(oc, oc) - r^2
	const XMFLOAT3 oc = Sub3(ray.pos, center);

	const float a = Dot3(ray.dir, ray.dir);
	const float b = Dot3(oc, ray.dir);
	const float c = Dot3(oc, oc) - radius * radius;

	// Direction nulle / dégénérée
	const float eps = 1e-12f;
	if ( a<=eps )
		return false;

	// Discriminant: (2b)^2 - 4ac = 4(b^2 - a c)
	const float disc = b*b - a*c;
	if ( disc<0.0f )
		return false;

	const float sqrtDisc = sqrtf(disc);

	// Racines: t = (-b ± sqrtDisc) / a
	// On veut le plus petit t >= 0
	float t0 = (-b - sqrtDisc) / a;
	float t1 = (-b + sqrtDisc) / a;

	// Trier t0 <= t1
	if ( t0>t1 )
	{
		float tmp = t0;
		t0 = t1;
		t1 = tmp;
	}

	float t = -1.0f;

	if ( t0>=0.0f )
	{
		t = t0; // entrée
	}
	else if ( t1>=0.0f )
	{
		// si "premier point forward" strict, choisir t1
		t = 0.0f;
	}
	else
	{
		return false; // les deux intersections sont derrière
	}

	outHit = Add3(ray.pos, Mul3(ray.dir, t));
	if ( pOutT )
		*pOutT = t;
	return true;
}

// Retourne true si intersection.
// outHit = point d’intersection (premier point rencontré pour t >= 0).
// outT = paramètre t (optionnel).
// outBary = barycentriques (u,v,w) optionnel, utile pour interpoler (normal, uv, etc.).
bool RayTriangle(cpu_ray& ray, XMFLOAT3& a, XMFLOAT3& b, XMFLOAT3& c, XMFLOAT3& outHit, float* pOutT , XMFLOAT3* pOutBary, bool cullBackFace)
{
	// Edges
	const XMFLOAT3 e1 = Sub3(b, a);
	const XMFLOAT3 e2 = Sub3(c, a);

	// Begin calculating determinant
	const XMFLOAT3 pvec = Cross3(ray.dir, e2);
	const float det = Dot3(e1, pvec);

	if ( cullBackFace )
	{
		if ( det<CPU_EPSILON )
			return false; // backface ou parallèle
		const XMFLOAT3 tvec = Sub3(ray.pos, a);
		const float u = Dot3(tvec, pvec);
		if ( u<0.0f || u>det )
			return false;

		const XMFLOAT3 qvec = Cross3(tvec, e1);
		const float v = Dot3(ray.dir, qvec);
		if ( v<0.0f || (u+v)>det )
			return false;

		const float t = Dot3(e2, qvec) / det;
		if ( t<0.0f )
			return false;

		outHit = Add3(ray.pos, Mul3(ray.dir, t));
		if ( pOutT )
			*pOutT = t;
		if ( pOutBary )
		{
			// u' = u/det, v' = v/det, w = 1-u'-v'
			const float invDet = 1.0f / det;
			const float uu = u * invDet;
			const float vv = v * invDet;
			pOutBary->x = uu;
			pOutBary->y = vv;
			pOutBary->z = 1.0f - uu - vv;
		}
		return true;
	}
	else
	{
		if ( fabsf(det)<CPU_EPSILON )
			return false; // parallel
		const float invDet = 1.0f / det;

		const XMFLOAT3 tvec = Sub3(ray.pos, a);
		const float u = Dot3(tvec, pvec) * invDet;
		if ( u<0.0f || u>1.0f )
			return false;

		const XMFLOAT3 qvec = Cross3(tvec, e1);
		const float v = Dot3(ray.dir, qvec) * invDet;
		if ( v<0.0f || (u+v)>1.0f )
			return false;

		const float t = Dot3(e2, qvec) * invDet;
		if ( t<0.0f )
			return false;

		outHit = Add3(ray.pos, Mul3(ray.dir, t));
		if ( pOutT )
			*pOutT = t;
		if ( pOutBary )
		{
			pOutBary->x = u;
			pOutBary->y = v;
			pOutBary->z = 1.0f - u - v;
		}
		return true;
	}
}

bool RayPlane(cpu_ray& ray, XMFLOAT3& point, XMFLOAT3& normal, float range, XMFLOAT3* outContact)
{

    XMVECTOR pStart = XMLoadFloat3(&ray.pos);

    XMVECTOR pMax = XMVectorAdd(pStart, XMVectorScale(XMLoadFloat3(&ray.dir), range));

    XMVECTOR deplacement = XMVectorSubtract(pStart, pMax);

    float fMax =XMVectorGetX(XMVector3Dot(XMLoadFloat3(&normal), deplacement));

    if (fMax < CPU_EPSILON)
        return false;

    XMVECTOR sToO = XMVectorSubtract(pStart, XMLoadFloat3(&point));

    float fToO = XMVectorGetX(XMVector3Dot(sToO, XMLoadFloat3(&normal)));

    float t = fToO / fMax;

    if (t < 0 || t > 1) return false;

    if (outContact != nullptr)
        XMStoreFloat3(outContact, XMVectorAdd(pStart, XMVectorScale(XMLoadFloat3(&ray.dir),range * t)));
    return true;


 }


std::optional<Contact> SphereSphere(const XMFLOAT3& c1, float r1,
                                    const XMFLOAT3& c2, float r2)
{
    XMVECTOR AB = XMVectorSubtract(XMLoadFloat3(&c2), XMLoadFloat3(&c1));

    float distSqr = XMVectorGetX(XMVector3LengthSq(AB));
    float rSum = r1 + r2;
    if (distSqr > rSum * rSum)
        return std::nullopt;

    if (distSqr < CPU_EPSILON)
    { // confondu
        // on pousse vers le haut
        Contact info;
        info.normal = {0, 1, 0};
        info.penetration = rSum;
        info.where = ContactType::POINT;

        XMStoreFloat3(&info.points[0],
                      XMVectorAdd(XMLoadFloat3(&c1),
                                  XMVectorScale(XMLoadFloat3(&info.normal), r1)));
        info.count = 1;
        return info;
    }

    float penetration = rSum - sqrt(distSqr);
    XMFLOAT3 normal;
    XMStoreFloat3(&normal, XMVector3Normalize(AB));

    Contact info;
    info.penetration = penetration;
    info.normal = normal;
    info.where = ContactType::POINT;

    XMStoreFloat3(
        &info.points[0],
        XMVectorAdd(XMLoadFloat3(&c1), XMVectorScale(XMLoadFloat3(&normal),
                                                     r1 - penetration * 0.5f)));
    info.count = 1;

    return info;
}

std::optional<Contact> AabbAabb(cpu_aabb& a, cpu_aabb& b)
{

    
    XMFLOAT3 sizeA;
    XMStoreFloat3(&sizeA, XMVectorSubtract(XMLoadFloat3(&a.max), XMLoadFloat3(&a.min)));

    XMFLOAT3 sizeB;
    XMStoreFloat3(&sizeB, XMVectorSubtract(XMLoadFloat3(&b.max), XMLoadFloat3(&b.min)));

    XMFLOAT3 centerA;
    XMStoreFloat3(&centerA, XMVectorAdd(XMLoadFloat3(&a.min), XMVectorScale(XMLoadFloat3(&sizeA), 0.5f)));

    XMFLOAT3 centerB;
    XMStoreFloat3(&centerB, XMVectorAdd(XMLoadFloat3(&b.min), XMVectorScale(XMLoadFloat3(&sizeB), 0.5f)));

    XMFLOAT3 delta;
    XMStoreFloat3(&delta, XMVectorSubtract(XMLoadFloat3(&centerA),XMLoadFloat3(&centerB)));


    if (std::abs(delta.x) > sizeA.x * 0.5f + sizeB.x * 0.5f &&
        std::abs(delta.y) > sizeA.y * 0.5f + sizeB.y * 0.5f &&
        std::abs(delta.z) > sizeA.z * 0.5f + sizeB.z * 0.5f) return std::nullopt;


    float minpene;

    if (std::abs(delta.x) > std::abs(delta.y) && std::abs(delta.x) > std::abs(delta.z)) return Contact{ delta.x, {1, 0, 0} };
    if (std::abs(delta.y) > std::abs(delta.x) && std::abs(delta.y) > std::abs(delta.z)) return Contact{ delta.y, {0, 1, 0} };
    if (std::abs(delta.z) > std::abs(delta.y) && std::abs(delta.z) > std::abs(delta.x)) return Contact{ delta.z, {0, 0, 1} };

    return std::nullopt; //jamais normalement

}

std::optional<Contact> AabbAabbInclusive(cpu_aabb& a, cpu_aabb& b)
{
	return AabbAabb(a, b); //flm
}

bool TestAxis(float ra, float rb, float distance, const AxisInfo& info, Contact& best) {
    if (fabsf(distance) > ra + rb) return false;
    float pene = (ra + rb) - fabsf(distance);
    if (pene < best.penetration) {
        best.penetration = pene;
        XMFLOAT3 newN;
        XMStoreFloat3(&newN, XMVectorScale(XMLoadFloat3(&info.normal), distance < 0.f ? -1.f : 1.f));
        best.normal = newN;
        best.where = info.where;
        best.indexA = info.indexA;
        best.indexB = info.indexB;
    }
    return true;
}

std::optional<Contact> ObbObb(cpu_obb& a, cpu_obb& b)
{
	// R[i][j] = dot(A.axis[i], B.axis[j])
	float R[3][3], AbsR[3][3];

	for ( int i=0 ; i<3 ; ++i )
	{
		for ( int j=0 ; j<3 ; ++j )
		{
			R[i][j] = a.axis[i].x * b.axis[j].x + a.axis[i].y * b.axis[j].y + a.axis[i].z * b.axis[j].z;
			AbsR[i][j] = fabsf(R[i][j]) + CPU_EPSILON;
		}
	}

	// t = centreB - centreA (world)
	float tW[3] =
	{
		b.center.x - a.center.x,
		b.center.y - a.center.y,
		b.center.z - a.center.z
	};

	// t exprimé dans la base de A
	float t[3] =
	{
		tW[0]*a.axis[0].x + tW[1]*a.axis[0].y + tW[2]*a.axis[0].z,
		tW[0]*a.axis[1].x + tW[1]*a.axis[1].y + tW[2]*a.axis[1].z,
		tW[0]*a.axis[2].x + tW[1]*a.axis[2].y + tW[2]*a.axis[2].z
	};

	const float aa[3] = { a.half.x, a.half.y, a.half.z };
	const float bb[3] = { b.half.x, b.half.y, b.half.z };

	float ra, rb;


    Contact best{ FLT_MAX, {0, 0, 0} };


	// 1) Axes de A
    for (int i = 0; i < 3; ++i)
    {
        ra = aa[i];
        rb = bb[0] * AbsR[i][0] + bb[1] * AbsR[i][1] + bb[2] * AbsR[i][2];
        if (!TestAxis(ra, rb, t[i], { a.axis[i], ContactType::FaceA, i, -1 }, best)) return std::nullopt;
    }
	

	// 2) Axes de B
	for ( int j=0 ; j<3 ; ++j )
	{
		ra = aa[0]*AbsR[0][j] + aa[1]*AbsR[1][j] + aa[2]*AbsR[2][j];
		rb = bb[j];

		float tOnBj = t[0]*R[0][j] + t[1]*R[1][j] + t[2]*R[2][j];
        if (!TestAxis(ra, rb, tOnBj, { b.axis[j], ContactType::FaceB, -1, j }, best)) return std::nullopt;
	}


    float dist;
    for (int i = 0; i < 3; ++i) {

        int i1 = (i + 1) % 3;
        int i2 = (i + 2) % 3;
        for (int j = 0; j < 3; ++j) {
            int j1 = (j + 1) % 3;
            int j2 = (j + 2) % 3;

            float len = sqrtf(std::max(0.f, 1.f - R[i][j] * R[i][j]));
            constexpr float parallelThreshold = 1e-3f;
            if (len < parallelThreshold) continue;

            XMFLOAT3 normal;
            XMStoreFloat3(&normal, XMVector3Normalize(XMVector3Cross(XMLoadFloat3(&a.axis[i]), XMLoadFloat3(&b.axis[j]))));

            float invLen = 1.f / len;

            dist = t[i2] * R[i1][j] - t[i1] * R[i2][j];
            ra = aa[i1] * AbsR[i2][j] + aa[i2] * AbsR[i1][j];
            rb = bb[j1] * AbsR[i][j2] + bb[j2] * AbsR[i][j1];

            dist *= invLen;
            ra *= invLen;
            rb *= invLen;

            if (!TestAxis(ra, rb, dist, { normal, ContactType::Edge, i, j }, best)) return std::nullopt;
        }
    }

    ComputeFaceContactPoints(a, b, best);

    return best;
}
std::optional<Contact> ObbSphere(const cpu_obb& a, const XMFLOAT3& c, float r)
{

    float localS[3];

    XMVECTOR dif = XMVectorSubtract(XMLoadFloat3(&c), XMLoadFloat3(&a.center));
    XMFLOAT3 difV;
    XMStoreFloat3(&difV, dif);

    float Half[3] = {a.half.x, a.half.y, a.half.z};

    XMVECTOR translation{};
    for (int i = 0; i < 3; i++)
    {
        float result = Dot3(difV, a.axis[i]);
        result = std::clamp(result, -Half[i], Half[i]);
        localS[i] = result;

        translation = XMVectorAdd(translation,
                                  XMVectorScale(XMLoadFloat3(&a.axis[i]), result));
    }

    XMVECTOR nearestPoint =
        XMVectorAdd(XMLoadFloat3(&a.center), translation); // sur le obb

    XMVECTOR deplacement = XMVectorSubtract(XMLoadFloat3(&c), nearestPoint);
    float distSqr = XMVectorGetX(XMVector3LengthSq(deplacement));
    if (distSqr > r * r)
        return std::nullopt;

    if (distSqr < CPU_EPSILON)
    { // la sphere est a l'interieur

        float minAxe = FLT_MAX;
        bool isPositive = false;
        int index = 0;
        for (int i = 0; i < 3; i++)
        {
            if (Half[i] - fabsf(localS[i]) < minAxe)
            {
                minAxe = fabsf(Half[i] - fabsf(localS[i]));
                isPositive = localS[i] > 0;
                index = i;
            }
        }

        Contact info;
        info.where = ContactType::POINT;
        info.normal = isPositive ? a.axis[index] : NegateXMFLOAT3(a.axis[index]);
        XMVECTOR outPoint = XMVectorAdd(
            XMLoadFloat3(&c), XMVectorScale(XMLoadFloat3(&info.normal), minAxe));
        XMStoreFloat3(&info.points[0], outPoint);
        info.count = 1;
        info.penetration = minAxe + r;

        return info;
    }

    Contact info;

    XMStoreFloat3(&info.normal, XMVector3Normalize(deplacement));
    info.where = ContactType::POINT;
    XMStoreFloat3(&info.points[0], nearestPoint);
    info.count = 1;
    info.penetration = r - sqrt(distSqr);

    return info;
}

void GetPointsFace(const cpu_obb& incidente, const XMFLOAT3& normal,
                   Face& face)
{
    float maxDot = 0.f;
    float maxSigned = 0.f;
    int index = 0;

    for (int i = 0; i < 3; ++i)
    {
        float dot = Dot3(normal, incidente.axis[i]);
        float value = fabsf(dot);
        if (value > maxDot)
        {
            maxDot = value;
            maxSigned = dot;
            index = i;
        }
    } // on a l'axe

    // on va jusqu'au centre de la face

    XMVECTOR boxCenter = XMLoadFloat3(&incidente.center);

    float half[3] = {incidente.half.x, incidente.half.y, incidente.half.z};

    XMVECTOR faceCenter = XMVectorAdd(
        boxCenter, XMVectorScale(XMLoadFloat3(&incidente.axis[index]),
                                 half[index] * (maxSigned < 0 ? -1.f : 1.f)));

    int otherIndexA = (index + 1) % 3;
    int otherIndexB = (index + 2) % 3;
    std::pair<int, int> paire[4] = {{-1, -1}, {1, -1}, {1, 1}, {-1, 1}};
    for (int i = 0; i < 4; i++)
    {

        XMVECTOR translation =
            XMVectorAdd(XMVectorScale(XMLoadFloat3(&incidente.axis[otherIndexA]),
                                      half[otherIndexA] * paire[i].first),
                        XMVectorScale(XMLoadFloat3(&incidente.axis[otherIndexB]),
                                      half[otherIndexB] * paire[i].second));

        XMStoreFloat3(&face.points[i], XMVectorAdd(faceCenter, translation));
    }
    XMStoreFloat3(&face.center, faceCenter);
    XMStoreFloat3(&face.center,
                  XMVectorScale(XMLoadFloat3(&incidente.axis[index]),
                                (maxSigned < 0) ? -1 : 1));
}

void GetPointOnEdge(const XMFLOAT3& center, const XMFLOAT3* axis, int baseAxis, const XMFLOAT3& half, const XMFLOAT3& collisionNormal, XMFLOAT3& out) {
    XMVECTOR vcenter = XMLoadFloat3(&center);

    int k1 = (baseAxis + 1) % 3;
    int k2 = (baseAxis + 2) % 3;
    float pHalf[3] = { half.x, half.y, half.z };
    XMVECTOR translation{};
    translation = XMVectorAdd(translation, XMVectorScale(XMLoadFloat3(&axis[k1]), pHalf[k1] * (Dot3(collisionNormal, axis[k1]) > 0 ? 1.f : -1.f)));
    translation = XMVectorAdd(translation, XMVectorScale(XMLoadFloat3(&axis[k2]), pHalf[k2] * (Dot3(collisionNormal, axis[k2]) > 0 ? 1.f : -1.f)));
    XMVECTOR PointOnEdge = XMVectorAdd(vcenter, translation);
    XMStoreFloat3(&out, PointOnEdge);
}

XMFLOAT3 NegateXMFLOAT3(const XMFLOAT3& in) {


    XMFLOAT3 out;
    XMStoreFloat3(&out, XMVectorScale(XMLoadFloat3(&in), -1));
    return out;

}

void ComputeEdgeContactPoints(const cpu_obb& a, const cpu_obb& b, Contact& c) {

    // trouver les droite qui collide
    XMFLOAT3 aPointOnEdge;
    GetPointOnEdge(a.center, a.axis, c.indexA, a.half, c.normal, aPointOnEdge);

    XMFLOAT3 bPointOnEdge;
    GetPointOnEdge(b.center, b.axis, c.indexB, b.half, NegateXMFLOAT3(c.normal),
                   bPointOnEdge);

    XMFLOAT3 r;
    XMStoreFloat3(&r, XMVectorSubtract(XMLoadFloat3(&aPointOnEdge),
                                       XMLoadFloat3(&bPointOnEdge)));

    float dB = Dot3(a.axis[c.indexA], b.axis[c.indexB]);
    float dC = Dot3(a.axis[c.indexA], r);
    float dF = Dot3(b.axis[c.indexB], r);

    float t = (dF - dB * dC) / (1 - dB * dB);
    float s = dB * t - dC;

    // closest point

    XMVECTOR P1 = XMVectorAdd(XMLoadFloat3(&aPointOnEdge),
                              XMVectorScale(XMLoadFloat3(&a.axis[c.indexA]), s));
    XMVECTOR P2 = XMVectorAdd(XMLoadFloat3(&bPointOnEdge),
                              XMVectorScale(XMLoadFloat3(&b.axis[c.indexB]), t));

    XMVECTOR mid = XMVectorAdd(P1, XMVectorScale(XMVectorSubtract(P2, P1), 0.5f));
    XMStoreFloat3(&c.points[0], mid);
    c.count = 1;
}
void ComputeFaceContactPoints(const cpu_obb& a, const cpu_obb& b, Contact& c) {



    if (c.where == ContactType::Edge) 
        return ComputeEdgeContactPoints(a, b, c);
 
    bool isRefA = c.where == ContactType::FaceA;
    const cpu_obb& reference = isRefA ? a : b;
    const cpu_obb& incidente = isRefA ? b : a;

    int refIndex = isRefA ? c.indexA : c.indexB;
    float refHalf[3] = { reference.half.x, reference.half.y, reference.half.z };
    XMFLOAT3 signedNormal;
    XMStoreFloat3(&signedNormal, XMVectorScale(XMLoadFloat3(&c.normal), (isRefA ? 1.f : -1.f)));

    XMVECTOR translation = XMVectorScale(XMLoadFloat3(&signedNormal), refHalf[refIndex]);
    XMVECTOR referenceFaceCenter = XMVectorAdd(translation, XMLoadFloat3(&reference.center));
    XMFLOAT3 referenceFaceCenterF;
    XMStoreFloat3(&referenceFaceCenterF, referenceFaceCenter);

    Face incidenteFace;

    XMFLOAT3 negaSignedNormal;
    XMStoreFloat3(&negaSignedNormal, XMVectorScale(XMLoadFloat3(&signedNormal), -1.f));

    GetPointsFace(incidente, negaSignedNormal, incidenteFace);


    int k1 = (refIndex + 1) % 3;
    int k2 = (refIndex + 2) % 3;
    Plane adjFace[4];
    adjFace[0].normal = reference.axis[k1];
    XMStoreFloat3(&adjFace[1].normal, XMVectorScale(XMLoadFloat3(&reference.axis[k1]), -1.f));
    adjFace[2].normal = reference.axis[k2];
    XMStoreFloat3(&adjFace[3].normal, XMVectorScale(XMLoadFloat3(&reference.axis[k2]), -1.f));


    adjFace[0].offset = Dot3(adjFace[0].normal, referenceFaceCenterF) + refHalf[k1];
    adjFace[1].offset = Dot3(adjFace[1].normal, referenceFaceCenterF) + refHalf[k1];
    adjFace[2].offset = Dot3(adjFace[2].normal, referenceFaceCenterF) + refHalf[k2];
    adjFace[3].offset = Dot3(adjFace[3].normal, referenceFaceCenterF) + refHalf[k2];



    XMFLOAT3 A[8], B[8];
    int count = 4;
    for (int i = 0; i < count; i++)
        A[i] = incidenteFace.points[i];

    XMFLOAT3* src = A;
    XMFLOAT3* dst = B;

    for (int i = 0; i < 4; i++)
    {
        count = ClipPolygonAgainstPlane(src, count, adjFace[i], dst);
        std::swap(src, dst);
        if (count == 0) break;
    }
    Plane refPlane;
    refPlane.normal = signedNormal;
    refPlane.offset = Dot3(signedNormal, referenceFaceCenterF);


    c.count = 0;
    for (int i = 0; i < count && i < 8; i++)
    {
        if (SignedDistance(refPlane, src[i]) <= 0) {
            c.points[c.count] = src[i];
            c.count++;
        }
    }
}

float SignedDistance(const Plane& p, const XMFLOAT3& point) {
    return Dot3(p.normal, point) - p.offset;
}

int ClipPolygonAgainstPlane(const XMFLOAT3* in, int inCount, const Plane& p, XMFLOAT3* out) {


    auto Intersect = [](const XMFLOAT3& S, const XMFLOAT3& E, float dS, float dE)->XMFLOAT3
        {
            float t = dS / (dS - dE);
            XMVECTOR arrete;
            arrete = XMVectorSubtract(XMLoadFloat3(&E), XMLoadFloat3(&S));

            XMVECTOR deplacement = XMVectorScale(arrete, t);

            XMFLOAT3 result;

            XMStoreFloat3(&result, XMVectorAdd(XMLoadFloat3(&S), deplacement));
            return result;
        };

    int outCount = 0;
    for (int i = 0; i < inCount; ++i) {

        float signedStart = SignedDistance(p, in[i]);
        float signedEnd = SignedDistance(p, in[(i+1)%inCount]);

        if (signedStart <= 0) {
            if (signedEnd <= 0) {
                out[outCount] = in[(i+1) % inCount];
                outCount++;
            }
            else {
                //on trouve le point exact ou la dist est 0
                out[outCount] = Intersect(in[i], in[(i + 1) % inCount], signedStart, signedEnd);
                outCount++;
            }
        }
        else {
            if (signedEnd <= 0) {
                //same
                out[outCount] = Intersect(in[i], in[(i + 1) % inCount], signedStart, signedEnd);
                outCount++;

                out[outCount] = in[(i + 1) % inCount];
                outCount++;
            }
            else {
                //nada les deux sont en dehors;
            }
        }
    }

    return outCount;
}

XMFLOAT3 SphericalPoint(float r, float theta, float phi)
{
	float st = sinf(theta);
	float ct = cosf(theta);
	float sp = sinf(phi);
	float cp = cosf(phi);
	return XMFLOAT3(r*st*cp, r*ct, r*st*sp);
}

RECT ComputeAspectFitRect(int contentW, int contentH, int winW, int winH)
{
	RECT r{0,0,0,0};
	if ( contentW<=0 || contentH<=0 || winW<=0 || winH<=0 )
		return r;

	const float sx = (float)winW / (float)contentW;
	const float sy = (float)winH / (float)contentH;
	const float s = sx<sy ? sx : sy;

	const int drawW = (int)std::lround(contentW * s);
	const int drawH = (int)std::lround(contentH * s);

	r.left = (winW - drawW) / 2;
	r.top = (winH - drawH) / 2;
	r.right = r.left + drawW;
	r.bottom = r.top + drawH;
	return r;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

byte* LoadFile(cstr path, int& size)
{
	byte* data = nullptr;
	FILE* file;
	if ( fopen_s(&file, path, "rb") )
		return data;
	fseek(file, 0, SEEK_END);
	size = ftell(file);
	fseek(file, 0, SEEK_SET);
	if ( size>0 )
	{
		data = new byte[size];
		fread(data, 1, size, file);
	}
	fclose(file);
	return data;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
}
