#include <stdlib.h>
#include "internal.h"
#include <c2d/texsurface.h>

struct C2D_TexSurface_s
{
	void *buffer;
	size_t pitch;
	C3D_Tex tex;
	Tex3DS_SubTexture subtex;
};

static const u8 TexToTransferFormat[] = {
	GX_TRANSFER_FMT_RGBA8,
	GX_TRANSFER_FMT_RGB8,
	GX_TRANSFER_FMT_RGB5A1,
	GX_TRANSFER_FMT_RGB565,
	GX_TRANSFER_FMT_RGBA4
};

static const size_t TexToTransferFormatSize = sizeof(TexToTransferFormat)/sizeof(*TexToTransferFormat);

static inline C2D_TexSurface C2Di_TexSurfaceAlloc(void)
{
	return (C2D_TexSurface)malloc(sizeof(struct C2D_TexSurface_s));
}

C2D_TexSurface C2D_TexSurfaceCreate(u16 width, u16 height, GPU_TEXCOLOR format, bool onVram)
{
	if (width < 64 || height < 64 || format >= TexToTransferFormatSize) return false;

	C2D_TexSurface surface = C2Di_TexSurfaceAlloc();
	if (!surface) {
		return NULL;
	}

	if (!C3D_TexInitWithParams(&surface->tex, NULL,
		(C3D_TexInitParams){ width, height, 0, format, GPU_TEX_2D, onVram })) {
		free(surface);
		return NULL;
	}

	surface->buffer = linearAlloc(surface->tex.size);
	if (!surface->buffer) {
		C3D_TexDelete(&surface->tex);
		free(surface);
		return NULL;
	}

	surface->pitch = surface->tex.size / surface->tex.height;
	surface->subtex.width = width;
	surface->subtex.height = height;
	surface->subtex.left = 0.0f;
	surface->subtex.top = 1.0f;
	surface->subtex.right = 1.0f;
	surface->subtex.bottom = 0.0f;
	return surface;
}

void C2D_TexSurfaceFree(C2D_TexSurface surface)
{
	C3D_TexDelete(&surface->tex);
	linearFree(surface->buffer);
	free(surface);
}

void *C2D_TexSurfaceGetBuffer(C2D_TexSurface surface, size_t *pitch)
{
	if (pitch)
		*pitch = surface->pitch;
	return surface->buffer;
}

void C2D_TexSurfaceSetViewableArea(C2D_TexSurface surface, int x, int y, u16 width, u16 height)
{
	surface->subtex.width = width;
	surface->subtex.height = height;
	surface->subtex.left = x/(float)surface->tex.width;
	surface->subtex.top = 1.0f - y/(float)surface->tex.height;
	surface->subtex.right = (x+width)/(float)surface->tex.width;
	surface->subtex.bottom = 1.0f - (y+height)/(float)surface->tex.height;
}

void C2D_TexSurfaceSetFilter(C2D_TexSurface surface, GPU_TEXTURE_FILTER_PARAM magFilter, GPU_TEXTURE_FILTER_PARAM minFilter)
{
	C3D_TexSetFilter(&surface->tex, magFilter, minFilter);
}

void C2D_TexSurfaceSetWrap(C2D_TexSurface surface, GPU_TEXTURE_WRAP_PARAM wrapS, GPU_TEXTURE_WRAP_PARAM wrapT)
{
	C3D_TexSetWrap(&surface->tex, wrapS, wrapT);
}

void C2D_TexSurfaceUpload(C2D_TexSurface surface)
{
	/* TODO: Allow the source and destination formats to be specified separately? */
	GX_TRANSFER_FORMAT fmt = TexToTransferFormat[surface->tex.fmt];

	u32 dim = GX_BUFFER_DIM(surface->tex.width, surface->tex.height);

	GSPGPU_FlushDataCache(surface->buffer, surface->tex.size);

	C3D_SyncDisplayTransfer((u32 *)surface->buffer, dim, (u32 *)surface->tex.data, dim,
		(GX_TRANSFER_FLIP_VERT(0) | GX_TRANSFER_OUT_TILED(1) | GX_TRANSFER_RAW_COPY(0) |
		GX_TRANSFER_IN_FORMAT(fmt) | GX_TRANSFER_OUT_FORMAT(fmt) |
		GX_TRANSFER_SCALING(GX_TRANSFER_SCALE_NO))
	);
}

C2D_Image C2D_TexSurfaceGetImage(C2D_TexSurface surface)
{
	C2D_Image ret = { &surface->tex, &surface->subtex };
	return ret;
}
