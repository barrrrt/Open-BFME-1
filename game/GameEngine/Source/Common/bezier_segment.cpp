// cl: /DNDEBUG /MD /EHsc /Igame/GameEngine/Include/Precompiled /Igame/GameEngine/Source/Common/System /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWLib
// stlport
#define D3DXMATRIX _D3DXMATRIX
#include <vector>
/*
**	Command & Conquer Generals Zero Hour(tm)
**	Copyright 2025 Electronic Arts Inc.
**
**	This program is free software: you can redistribute it and/or modify
**	it under the terms of the GNU General Public License as published by
**	the Free Software Foundation, either version 3 of the License, or
**	(at your option) any later version.
**
**	This program is distributed in the hope that it will be useful,
**	but WITHOUT ANY WARRANTY; without even the implied warranty of
**	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
**	GNU General Public License for more details.
**
**	You should have received a copy of the GNU General Public License
**	along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

////////////////////////////////////////////////////////////////////////////////
//																																						//
//  (c) 2001-2003 Electronic Arts Inc.																				//
//																																						//
////////////////////////////////////////////////////////////////////////////////


#include "prerts.h"
#include "coord.h"
#include "bezier_segment.h"
#include "bez_fwd_iterator.h"

#include "d3dx8math.h"

// Retail BezierSegment::BezierSegment (0x000B6D00) is implemented in BezierSegmentConstructionAndLength.cpp.

//-------------------------------------------------------------------------------------------------
// ?BezierSegment::BezierSegment present-unmatched
// Helper copy: the retail definition lives in BezierSegment.cpp.
// Inline keeps this one a select-any COMDAT, so the two do not collide.
inline __declspec(noinline) BezierSegment::BezierSegment(Real x0, Real y0, Real z0, 
														 Real x1, Real y1, Real z1, 
														 Real x2, Real y2, Real z2, 
														 Real x3, Real y3, Real z3)
{
	m_controlPoints[0].x = x0;
	m_controlPoints[0].y = y0;
	m_controlPoints[0].z = z0;

	m_controlPoints[1].x = x1;
	m_controlPoints[1].y = y1;
	m_controlPoints[1].z = z1;

	m_controlPoints[2].x = x2;
	m_controlPoints[2].y = y2;
	m_controlPoints[2].z = z2;

	m_controlPoints[3].x = x3;
	m_controlPoints[3].y = y3;
	m_controlPoints[3].z = z3;
}

// ?BezierSegment::BezierSegment present-unmatched
// Helper copy: the retail definition lives in BezierSegment.cpp.
// Inline keeps this one a select-any COMDAT, so the two do not collide.
inline __declspec(noinline) BezierSegment::BezierSegment(Real cp[12])
{
	m_controlPoints[0].x = cp[0];
	m_controlPoints[0].y = cp[1];
	m_controlPoints[0].z = cp[2];

	m_controlPoints[1].x = cp[3];
	m_controlPoints[1].y = cp[4];
	m_controlPoints[1].z = cp[5];

	m_controlPoints[2].x = cp[6];
	m_controlPoints[2].y = cp[7];
	m_controlPoints[2].z = cp[8];

	m_controlPoints[3].x = cp[9];
	m_controlPoints[3].y = cp[10];
	m_controlPoints[3].z = cp[11];
}

// ?BezierSegment::BezierSegment present-unmatched
// Helper copy: the retail definition lives in BezierSegment.cpp.
// Inline keeps this one a select-any COMDAT, so the two do not collide.
inline __declspec(noinline) BezierSegment::BezierSegment(const Coord3D& cp0, const Coord3D& cp1, const Coord3D& cp2, const Coord3D& cp3)
{
	m_controlPoints[0] = cp0;
	m_controlPoints[1] = cp1;
	m_controlPoints[2] = cp2;
	m_controlPoints[3] = cp3;
}

// Retail BezierSegment::BezierSegment (0x000B6F00) is implemented in BezierSegmentConstructionAndLength.cpp.


//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
// BezierSegment::splitSegmentAtT (0x000B6FA0) is implemented in Bezier/BezierSegment.cpp.

// Keeps the out-of-line Coord3D::add this unit owns.
// ?forceCoord3DAdd@@YAPAXXZ absent-from-retail
void *forceCoord3DAdd()
{
	void (Coord3D::*function)(const Coord3D *) = &Coord3D::add;
	return *(void **)&function;
}

//-------------------------------------------------------------------------------------------------
// The Basis Matrix for a bezier segment
// The basis matrix is defined in Bezier/BezierSegment.cpp.
