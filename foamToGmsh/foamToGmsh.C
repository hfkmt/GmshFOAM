/*---------------------------------------------------------------------------*\
  =========                 |
  \\      /  F ield         | OpenFOAM: The Open Source CFD Toolbox
   \\    /   O peration     |
    \\  /    A nd           | Copyright (C)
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

Description
    Converts foam output fields to Gmsh view format files.

\*---------------------------------------------------------------------------*/

#include "argList.H"

#include "gmshMessageStream.H"
#include "gmshViews.H"

using namespace Foam;

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

// Main program:
int main(int argc, char *argv[])
{
    argList::noParallel();
    argList::addBoolOption("splitTimeStepsByMeshMotion", "split time steps by mesh motion");
    argList::addOption("startTime", "time", "time (\"latestTime\" for the latest time)");
    argList::addOption("verbosity", "level", "verbosity (0-5; defaults to 3)");
    argList::addBoolOption("noFields", "do not require fields (no error if no fields found)");

#   include "setRootCase.H"
    gInfo << endl;

    const bool noFields = args.found("noFields");

    gmshViews::gmshViewsOptions opt;

    opt.nOptions_ = 3;
    opt.splitTimeStepsByMeshMotion_
        = args.found("splitTimeStepsByMeshMotion");
    opt.noFields_ = noFields;

    if(args.found("startTime"))
    {
        opt.startTimeStr_ = args.get<string>("startTime");
    }
    else
    {
        opt.startTimeStr_ = "";
    }

    opt.verbosity_ = 3; // along with the gmsh default setting of 3
    if(args.found("verbosity"))
    {
        opt.verbosity_ = args.get<label>("verbosity");
    }

    // initialization and validity check
    bool good;
    gmshViews views(good, args.rootPath(), args.caseName(), opt);
    if(!good)
    {
        if(noFields)
        {
            gInfo(opt.verbosity_ >= 1) << "No valid field found. "
                << "Skipping field conversion (-noFields specified)." << endl;
            gInfo(opt.verbosity_ >= 1) << endl << "End\n" << endl;
            return 0;
        }
        else
        {
            FatalErrorInFunction << "No valid field found." << nl
                << "    Use -noFields option to skip field conversion."
                << exit(FatalError);
        }
    }

    // set the folder where the view files go
    const fileName gmshViewsFolder = args.rootPath()/args.caseName()/"Gmsh";
    if(isDir(gmshViewsFolder))
    {
        gInfo(opt.verbosity_ >= 3) << endl << "Removing old Gmsh files in "
            << gmshViewsFolder << endl;
        rmDir(gmshViewsFolder);
    }
    mkDir(gmshViewsFolder);

    // do conversion
    views.convert(gmshViewsFolder);

    gInfo(opt.verbosity_ >= 1) << endl << "End\n" << endl;

    return 0;
}


// ************************************************************************* //
