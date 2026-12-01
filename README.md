*This project has been created as part of the 42 curriculum by ecarbona.*

# Scop

## Description

Scop is a small 3D viewer written in **C++17** with **OpenGL**. It loads a 3D model in the **Wavefront `.obj`** format and shows it in a window, in perspective, rotating around its own center.

The goal of the project is to understand the basics of GPU rendering without relying on helper libraries: writing GLSL shaders, sending geometry to the GPU through buffers (VAO / VBO / EBO), and building the transformation matrices (model, view, projection) by hand. **Qt 6** is used only to create the window and the OpenGL context and to handle input. Parsing the model and all the matrix math are implemented from scratch.

### Features

- **Custom `.obj` parser**: reads vertices (`v`) and faces (`f`); quads are split into two triangles.
- **Automatic normalization**: the model is centered on its bounding box and scaled to fit the view, whatever its original size.
- **Custom matrix library** (`Matrix4`): translation, scaling, X/Y/Z rotations, perspective projection and multiplication, passed to the vertex shader as a single MVP matrix.
- **Flat shading**: each face is drawn in a shade of gray, so the faces of the model are easy to tell apart.
- **Texture**: a texture (`resources/brickwall.bmp`) is applied with UV coordinates generated from the vertex position (planar mapping), because the `.obj` texture coordinates aren't used.
- **Smooth transition** between the colored faces and the texture: the two are blended progressively in the fragment shader.
- **Interactive controls**: rotation, panning and zoom with the mouse, auto-rotation, reset, and an on-screen help panel.

## Instructions

### Requirements

- A C++17 compiler, CMake ≥ 3.16 and `make`
- Qt 6 (`Widgets`, `OpenGLWidgets`)
- An OpenGL implementation (Mesa or a GPU driver)

On Debian/Ubuntu you can install everything with:

```bash
make deps
```

On the 42 machines (no `sudo`), use the provided Nix environment instead. It also enables Mesa software rendering (`llvmpipe`), so it works without a GPU driver:

```bash
nix-shell
```

### Compilation

```bash
make          # configure with CMake, build and copy the ./scop binary to the root
make clean    # remove the build/ directory
make fclean   # also remove the binary
make re       # full rebuild
```

### Execution

```bash
./scop <file.obj>
# example
./scop resources/42.obj
```

Run it **from the project root**: the shaders (`shaders/vertex.glsl`, `shaders/fragment.glsl`) and the texture (`resources/brickwall.bmp`) are loaded with relative paths.

### Controls

Press **E** to show or hide the controls panel in the window.

| Input | Action |
|---|---|
| Left mouse drag | Rotate the model |
| Right mouse drag | Move the model |
| Mouse wheel | Zoom in / out |
| `Space` | Toggle auto-rotation |
| `T` | Switch between colored faces and texture (smooth transition) |
| `R` | Reset position and rotation |
| `E` | Show / hide the controls panel |

### Limitations

- Only the `v` and `f` lines of the `.obj` file are read. Normals (`vn`), texture coordinates (`vt`) and materials (`.mtl`) are ignored.
- Faces must be written as plain vertex indices (`f 1 2 3` or `f 1 2 3 4`); the `f 1/1/1 …` form and negative indices aren't supported.

## Resources

### Documentation

- [LearnOpenGL](https://learnopengl.com/): shaders, buffers, textures, coordinate systems
- [OpenGL 4 reference pages](https://registry.khronos.org/OpenGL-Refpages/gl4/)
- [GLSL specification](https://registry.khronos.org/OpenGL/index_gl.php)
- [Qt 6 – QOpenGLWidget](https://doc.qt.io/qt-6/qopenglwidget.html) and [QOpenGLExtraFunctions](https://doc.qt.io/qt-6/qopenglextrafunctions.html)
- [Wavefront OBJ file format](https://paulbourke.net/dataformats/obj/)
- [Song Ho Ahn – OpenGL projection matrix](https://www.songho.ca/opengl/gl_projectionmatrix.html)
- [Scratchapixel – geometry and transformation matrices](https://www.scratchapixel.com/lessons/mathematics-physics-for-computer-graphics/geometry/)

### Use of AI

AI (Claude) was used as a support tool, not to generate the project as a whole:

- **Learning and explanations**: understanding the OpenGL pipeline (VAO/VBO/EBO, shaders, uniforms) and the math behind the model, view and perspective matrices.
- **Debugging**: setting up the OpenGL context with Qt and software rendering on the 42 machines (`shell.nix`).
- **Documentation**: drafting and structuring this README.

All the code was reviewed, understood and adapted by the author.
