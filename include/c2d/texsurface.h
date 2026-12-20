/**
 * @file texsurface.h
 * @brief Texture surface management
 */
#pragma once
#include "base.h"

struct C2D_TexSurface_s;
typedef struct C2D_TexSurface_s* C2D_TexSurface;

/** @defgroup TexSurface Texture surface functions
 *  @{
 */

/** @brief Creates a new texture surface
 *  @param[in] width Specifies width of texture. (must be a power of 2)
 *  @param[in] height Specifies height of texture. (must be a power of 2)
 *  @param[in] format Specifies texture format
 *  @param[in] onVram Specifies whether to allocate texture data in VRAM or linear memory
 *  @returns Texture surface handle (or NULL on failure)
 */
C2D_TexSurface C2D_TexSurfaceCreate(u16 width, u16 height, GPU_TEXCOLOR format, bool onVram);

/** @brief Free a texture surface
 *  @param[in] surface Texture surface handle
 */
void C2D_TexSurfaceFree(C2D_TexSurface surface);

/** Access the pixel data for the texture surface
 *  @param[out] pitch Pointer to output the pitch to (or NULL)
 *  @returns Pointer to the pixel data
 */
void *C2D_TexSurfaceGetBuffer(C2D_TexSurface surface, size_t *pitch);

/** Set the viewable area of the texture surface
 *  @param[in] x Specifies the x offset of the texture surface
 *  @param[in] y Specifies the y offset of the texture surface
 *  @param[in] width Specifies the width of the texture surface
 *  @param[in] height Specifies the height of the texture surface
 */
void C2D_TexSurfaceSetViewableArea(C2D_TexSurface surface, int x, int y, u16 width, u16 height);

/** @brief Set a surface's texture filter
 *  @param[in] surface Texture surface handle
 *  @param[in] magFilter the magnification filter
 *  @param[in] minFilter the minification filter
 */
void C2D_TexSurfaceSetFilter(C2D_TexSurface surface, GPU_TEXTURE_FILTER_PARAM magFilter, GPU_TEXTURE_FILTER_PARAM minFilter);

/** @brief Set a surface's texture wrap mode
 *  @param[in] surface Texture surface handle
 *  @param[in] wrapS texture wrap S parameter
 *  @param[in] wrapT texture wrap T parameter
 */
void C2D_TexSurfaceSetWrap(C2D_TexSurface surface, GPU_TEXTURE_WRAP_PARAM wrapS, GPU_TEXTURE_WRAP_PARAM wrapT);

/** @brief Upload the contents of the surface to the texture
 *  @param[in] surface Texture surface handle
 */
void C2D_TexSurfaceUpload(C2D_TexSurface surface);

/** @brief Retrieves the image from the specified texture surface
 *  @param[in] surface Texture surface handle
 *  @returns Image object
 */
C2D_Image C2D_TexSurfaceGetImage(C2D_TexSurface surface);

/** @} */
