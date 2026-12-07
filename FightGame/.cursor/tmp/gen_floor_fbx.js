// Generate Floor.fbx (ASCII): unit cube, top/bottom 64x64 subdivided, sides simple quads.
const fs = require("fs");
const path = require("path");

const SEG = 64;
const OUT = path.resolve(__dirname, "../../Assets/Model/Floor.fbx");

const verts = [];
const norms = []; // per polygon-vertex (3 per triangle)
const uvs = [];   // per polygon-vertex
const polys = []; // triples of vertex indices; last of each poly stored as ~idx for FBX

function addVert(x, y, z) {
  verts.push(x, y, z);
  return (verts.length / 3) - 1;
}

function addTri(i0, i1, i2, nx, ny, nz, uvs3) {
  // FBX PolygonVertexIndex: last index is bitwise complement
  polys.push(i0, i1, ~i2);
  for (let k = 0; k < 3; k++) {
    norms.push(nx, ny, nz);
  }
  for (let k = 0; k < 3; k++) {
    uvs.push(uvs3[k][0], uvs3[k][1]);
  }
}

// --- Top / Bottom grids ---
function buildFaceGrid(y, normalY) {
  const base = verts.length / 3;
  for (let j = 0; j <= SEG; j++) {
    for (let i = 0; i <= SEG; i++) {
      const u = i / SEG;
      const v = j / SEG;
      const x = -0.5 + u;
      const z = -0.5 + v;
      addVert(x, y, z);
    }
  }
  const stride = SEG + 1;
  for (let j = 0; j < SEG; j++) {
    for (let i = 0; i < SEG; i++) {
      const i00 = base + j * stride + i;
      const i10 = i00 + 1;
      const i01 = i00 + stride;
      const i11 = i01 + 1;
      const u0 = i / SEG, u1 = (i + 1) / SEG;
      const v0 = j / SEG, v1 = (j + 1) / SEG;
      if (normalY > 0) {
        // +Y: winding for outward normal
        addTri(i00, i01, i10, 0, 1, 0, [[u0, v0], [u0, v1], [u1, v0]]);
        addTri(i10, i01, i11, 0, 1, 0, [[u1, v0], [u0, v1], [u1, v1]]);
      } else {
        // -Y
        addTri(i00, i10, i01, 0, -1, 0, [[u0, v0], [u1, v0], [u0, v1]]);
        addTri(i10, i11, i01, 0, -1, 0, [[u1, v0], [u1, v1], [u0, v1]]);
      }
    }
  }
}

buildFaceGrid(0.5, 1);
buildFaceGrid(-0.5, -1);

// --- Side faces (single quad each) ---
function addSide(x0, y0, z0, x1, y1, z1, x2, y2, z2, x3, y3, z3, nx, ny, nz) {
  const a = addVert(x0, y0, z0);
  const b = addVert(x1, y1, z1);
  const c = addVert(x2, y2, z2);
  const d = addVert(x3, y3, z3);
  // a--b
  // |  |
  // d--c  (quad a,b,c,d) -> tris a,b,c and a,c,d with outward normal
  addTri(a, b, c, nx, ny, nz, [[0, 0], [1, 0], [1, 1]]);
  addTri(a, c, d, nx, ny, nz, [[0, 0], [1, 1], [0, 1]]);
}

// -Z
addSide(-0.5, 0.5, -0.5, 0.5, 0.5, -0.5, 0.5, -0.5, -0.5, -0.5, -0.5, -0.5, 0, 0, -1);
// +Z
addSide(0.5, 0.5, 0.5, -0.5, 0.5, 0.5, -0.5, -0.5, 0.5, 0.5, -0.5, 0.5, 0, 0, 1);
// -X
addSide(-0.5, 0.5, 0.5, -0.5, 0.5, -0.5, -0.5, -0.5, -0.5, -0.5, -0.5, 0.5, -1, 0, 0);
// +X
addSide(0.5, 0.5, -0.5, 0.5, 0.5, 0.5, 0.5, -0.5, 0.5, 0.5, -0.5, -0.5, 1, 0, 0);

const vertCount = verts.length / 3;
const polyIndexCount = polys.length;
const triCount = polyIndexCount / 3;
const normalCount = norms.length / 3;
const uvCount = uvs.length / 2;

function fmtArray(arr, perLine) {
  const parts = [];
  for (let i = 0; i < arr.length; i += perLine) {
    const slice = arr.slice(i, i + perLine);
    parts.push(slice.map((n) => (Number.isInteger(n) ? String(n) : n.toFixed(6))).join(","));
  }
  return parts.join(",\n");
}

const content = `; FBX 7.4.0 project file
; Generated subdivided Floor (top/bottom ${SEG}x${SEG})
FBXHeaderExtension:  {
\tFBXHeaderVersion: 1003
\tFBXVersion: 7400
\tCreator: "FightGame gen_floor_fbx.js"
}
GlobalSettings:  {
\tVersion: 1000
\tProperties70:  {
\t\tP: "UpAxis", "int", "Integer", "",1
\t\tP: "UpAxisSign", "int", "Integer", "",1
\t\tP: "FrontAxis", "int", "Integer", "",2
\t\tP: "FrontAxisSign", "int", "Integer", "",1
\t\tP: "CoordAxis", "int", "Integer", "",0
\t\tP: "CoordAxisSign", "int", "Integer", "",1
\t\tP: "UnitScaleFactor", "double", "Number", "",1
\t}
}
Documents:  {
\tCount: 1
\tDocument: 1000000, "", "Scene" {
\t\tProperties70:  {
\t\t\tP: "SourceObject", "object", "", ""
\t\t\tP: "ActiveAnimStackName", "KString", "", "", ""
\t\t}
\t\tRootNode: 0
\t}
}
References:  {
}
Definitions:  {
\tVersion: 100
\tCount: 3
\tObjectType: "GlobalSettings" {
\t\tCount: 1
\t}
\tObjectType: "Model" {
\t\tCount: 1
\t}
\tObjectType: "Geometry" {
\t\tCount: 1
\t}
}
Objects:  {
\tGeometry: 2000000, "Geometry::Floor", "Mesh" {
\t\tVertices: *${verts.length} {
\t\t\ta: ${fmtArray(verts, 12)}
\t\t}
\t\tPolygonVertexIndex: *${polyIndexCount} {
\t\t\ta: ${fmtArray(polys, 24)}
\t\t}
\t\tGeometryVersion: 124
\t\tLayerElementNormal: 0 {
\t\t\tVersion: 101
\t\t\tName: ""
\t\t\tMappingInformationType: "ByPolygonVertex"
\t\t\tReferenceInformationType: "Direct"
\t\t\tNormals: *${norms.length} {
\t\t\t\ta: ${fmtArray(norms, 12)}
\t\t\t}
\t\t}
\t\tLayerElementUV: 0 {
\t\t\tVersion: 101
\t\t\tName: "UVMap"
\t\t\tMappingInformationType: "ByPolygonVertex"
\t\t\tReferenceInformationType: "Direct"
\t\t\tUV: *${uvs.length} {
\t\t\t\ta: ${fmtArray(uvs, 8)}
\t\t\t}
\t\t}
\t\tLayerElementMaterial: 0 {
\t\t\tVersion: 101
\t\t\tName: ""
\t\t\tMappingInformationType: "AllSame"
\t\t\tReferenceInformationType: "IndexToDirect"
\t\t\tMaterials: *1 {
\t\t\t\ta: 0
\t\t\t}
\t\t}
\t\tLayer: 0 {
\t\t\tVersion: 100
\t\t\tLayerElement:  {
\t\t\t\tType: "LayerElementNormal"
\t\t\t\tTypedIndex: 0
\t\t\t}
\t\t\tLayerElement:  {
\t\t\t\tType: "LayerElementMaterial"
\t\t\t\tTypedIndex: 0
\t\t\t}
\t\t\tLayerElement:  {
\t\t\t\tType: "LayerElementUV"
\t\t\t\tTypedIndex: 0
\t\t\t}
\t\t}
\t}
\tModel: 1000001, "Model::Floor", "Mesh" {
\t\tVersion: 232
\t\tProperties70:  {
\t\t\tP: "Inheritance", "enum", "", "",1
\t\t\tP: "DefaultAttributeIndex", "int", "Integer", "",0
\t\t}
\t\tShading: Y
\t\tCulling: "CullingOff"
\t}
}
Connections:  {
\tC: "OO",1000001,0
\tC: "OO",2000000,1000001
}
`;

fs.writeFileSync(OUT, content, "utf8");
console.log(JSON.stringify({
  out: OUT,
  verts: vertCount,
  tris: triCount,
  normals: normalCount,
  uvs: uvCount,
  bytes: fs.statSync(OUT).size
}, null, 2));
