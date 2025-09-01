# CVAS ENGINE TODO LIST

## Core Engine
- [ ] String formatting and getting rid of stdio.
- [ ] _Atoi_ etc. (Implemted along with string formatting)
- [ ] In engine string implementation
- [ ] Linear, pool, dynamic allocators
- [ ] Queues, stacks, ring queue data structures
- [ ] Rework hashmap collisions
- [ ] Job system (Requires threading)
- [ ] My own png, bmp, tga loader. (Get rid of stbi helper)
- [ ] Asset system
- [ ] Profiling

## Renderer
- [ ] Decouple swapchain resolution and display resolution
- [ ] Remove abstractions of Device and swapchain(They should only be used on the backend)
- [ ] Resource system to handle materials, meshes, textures(Right now they are handled on the client side)
- [ ] Robust material-texture-mesh systems
- [ ] ECS
- [ ] Blinn-Phong reflection model
- [ ] Accept normal maps, specular maps etc. in shader 
- [ ] Multiple lights
- [ ] Font system, font rendering
- [ ] Point lights, directional lights
- [ ] Set viewports and scissor rects from the client side
- [ ] Vulkan, OpenGL implementations (Might take a while)

### D3D12
- [ ] Static samplers for D3D12
- [ ] Batch rendering

## Platform
- [ ] Exclusive fullscreen support
- [ ] Threading support

### Windows
- [ ] Create threads
- [ ] Mutex
- [ ] Semaphores

### Linux
- [ ] Linux platform layer implementation

## Math
- [ ] Quaternions _quaternion.h_
- [ ] SIMD
- [ ] Better algorithms for sine-cosine calculations
- [ ] _tan_, _atan_ without having to calculate _sin_ and _cos_ first
- [ ] Floating point helper functions
- [ ] Basic math helper functions such as pow
- [ ] Vector conversion from 4 dimensional to 3 dimensional etc.
- [ ] Random number generation
- [ ] Better approximations of _sin_, _tan_ and _sqrt_ 

## Misc
- [ ] Documentation.
- [ ] Rework resizing, resize at the end of the frame or something simillar
- [ ] Decouple buffers from meshes-textures etc.
- [ ] Upload per-frame, per-object buffers to shader
- [ ] Sound
- [ ] UI
- [ ] Some code needs rewriting (Check TODOS in files)

## External tools.
- [ ] Create a _python_ program that compiles a shader given a filepath
- [ ] Create a _c_ program to run tests on different engine functions
