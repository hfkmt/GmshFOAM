/*---------------------------------------------------------------------------*\
  =========                 |
  \\      /  F ield         | OpenFOAM: The Open Source CFD Toolbox
   \\    /   O peration     |
    \\  /    A nd           |
     \\/     M anipulation  |
-------------------------------------------------------------------------------
License
    OpenFOAM is free software; you can redistribute it and/or modify it
    under the terms of the GNU General Public License as published by the
    Free Software Foundation; either version 2 of the License, or (at your
    option) any later version.

    OpenFOAM is distributed in the hope that it will be useful, but WITHOUT
    ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
    FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License
    for more details.

    You should have received a copy of the GNU General Public License
    along with OpenFOAM; if not, write to the Free Software Foundation,
    Inc., 51 Franklin St, Fifth Floor, Boston, MA 02110-1301 USA

Class

Description
    Simple compatibility mechanism across different versions of OpenFOAM.
    Updated for OpenFOAM v2406 (ESI/OpenCFD version).

SourceFiles

\*---------------------------------------------------------------------------*/

#ifndef gmshFoamConfig_H
#define gmshFoamConfig_H

// OpenFOAM v2406 and later (ESI/OpenCFD versions) always have these features
// For com versions, WM_PROJECT_VERSION is like "v2406"
// For foundation versions, it's like "11"

// Detect OpenFOAM version type
// ESI/OpenCFD versions start with 'v' (e.g., v2406)
// Foundation versions are numeric (e.g., 11)

// For OpenFOAM v2406+, these features are always available:
// - Time(root, case) constructor without controlDict
// - symmTensor support
// - fvsPatchField support

#define WITH_NOREAD_TIME_CTOR 1
#define WITH_SYMMTENSOR 1
#define WITH_FVSPATCHFIELD 1

// API version for detecting newer APIs (v2406 = 2406)
#ifndef OPENFOAM
#define OPENFOAM 2406
#endif

#endif
