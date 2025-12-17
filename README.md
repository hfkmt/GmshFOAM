# GmshFOAM

GmshFOAM is a set of tools for interoperability between [OpenFOAM](https://www.openfoam.com/) and [Gmsh](https://gmsh.info/).

## License

This software is licensed under the GNU General Public License v3 (GPLv3). See the [LICENSE](LICENSE) file for details.

Original code by Takuya OSHIMA <oshima@eng.niigata-u.ac.jp>

## Components

- **gmsh2ToFoam** - Convert Gmsh .msh or .geo files to OpenFOAM polyMesh
- **foamToGmsh** - Convert OpenFOAM fields to Gmsh view format
- **foamMeshToGmsh** - Convert OpenFOAM polyMesh to Gmsh .msh format
- **gmshFoamMonitor** - Real-time monitoring of OpenFOAM runs in Gmsh
- **libgmshFoam** - Shared library for mesh conversion
- **libgmshMessageStream** - Message stream library

## Requirements

- OpenFOAM v2406 or compatible
- Gmsh (for visualization)

## Installation

1. Source your OpenFOAM environment:
   ```bash
   source /path/to/OpenFOAM-v2406/etc/bashrc
   ```

2. Build all components:
   ```bash
   ./Allwmake
   ```

3. Clean build (if needed):
   ```bash
   ./Allwclean
   ```

## Usage

### gmsh2ToFoam
Convert Gmsh mesh to OpenFOAM:
```bash
gmsh2ToFoam mesh.msh
gmsh2ToFoam mesh.geo  # Runs Gmsh automatically
```

### foamToGmsh
Convert OpenFOAM fields to Gmsh views:
```bash
foamToGmsh
foamToGmsh -noFields  # Skip if no fields found
foamToGmsh -startTime latestTime
```

### foamMeshToGmsh
Export OpenFOAM mesh to Gmsh format:
```bash
foamMeshToGmsh
```
Output is written to `gmshInterface/` directory.

## Changelog

See [HISTORY](HISTORY) file for detailed change history.

### OpenFOAM v2406 Support (17/Dec/2025)

This fork adds compatibility with OpenFOAM v2406. Key changes include:

#### API Updates
| Old (pre-v2406) | New (v2406) |
|-----------------|-------------|
| `cellModeller.H` | `cellModel.H` |
| `FatalErrorIn(...)` | `FatalErrorInFunction` |
| `argList::validOptions.insert()` | `argList::addBoolOption()`/`addOption()` |
| `args.options().found()` | `args.found()` |
| `args.options()["key"]` | `args.get<Type>("key")` |
| `IOobject::headerOk()` | `IOobject::typeHeaderOk<Type>()` |
| `dir()` | `isDir()` |
| `f.normal(points)` | `f.areaNormal(points)` |
| `allFaces()` / `allPoints()` | `faces()` / `points()` |
| `findIndex(list, val)` | `list.found(val)` / `list.find(val)` |
| `unallocLabelList` | `labelUList` |
| `bandCompression()` | `meshTools::bandCompression()` |

#### Bug Fixes
- Fixed Gmsh .msh output: node/element numbering now correctly starts from 1
- Fixed PhysicalNames section format with proper dimension field
- Fixed const correctness issues

#### New Features
- Added `-noFields` option to `foamToGmsh` to skip field conversion

#### Modified Files
- `gmshFoamConfig.H` - Version detection macros
- `libgmshFoam/Make/options` - Build configuration
- `libgmshFoam/gmshMesh/*.C` - Mesh reading
- `libgmshFoam/gmshViews/*.C,H` - Field visualization
- `libgmshFoam/polyMeshConversion/polyMeshConversion.C` - Mesh conversion
- `libgmshFoam/polyMeshToGmsh/polyMeshToGmsh.C,H` - Mesh export
- `gmsh2ToFoam/gmsh2ToFoam.C` - Gmsh to OpenFOAM converter
- `foamToGmsh/foamToGmsh.C` - Field exporter
- `foamMeshToGmsh/foamMeshToGmsh.C` - Mesh exporter
- `gmshFoamMonitor/gmshFoamMonitor.C` - Monitoring tool
- `gmshFoamMonitor/GmshClient.h` - Socket communication

## Known Limitations

- Polyhedral cells (from snappyHexMesh) cannot be exported to Gmsh format
  - Gmsh only supports standard element types (tet, hex, prism, pyramid)
  - Use `foamToVTK` for polyhedral meshes

## Contributing

Contributions are welcome. Please ensure that:
1. The GPLv3 license is preserved
2. Original copyright notices in source headers are retained
3. Changes are documented in HISTORY file

