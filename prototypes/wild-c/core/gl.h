// The part of OpenGL ES 3 we use. In a browser web/host.js answers these names with WebGL 2, on a phone it is the system's own library
#pragma once
#define GL(r,n,...) r n(__VA_ARGS__);
#ifdef __cplusplus
extern "C"{
#endif
GL(u32,glCreateShader,u32)GL(void,glShaderSource,u32,i32,const char*const*,const i32*)GL(void,glCompileShader,u32)GL(u32,glCreateProgram,void)GL(void,glAttachShader,u32,u32)GL(void,glLinkProgram,u32)GL(void,glUseProgram,u32)GL(i32,glGetUniformLocation,u32,const char*)
GL(void,glUniform1i,i32,i32)GL(void,glUniform4f,i32,float,float,float,float)GL(void,glUniform4fv,i32,i32,const float*)GL(void,glUniformMatrix4fv,i32,i32,u8,const float*)GL(void,glGenBuffers,i32,u32*)GL(void,glBindBuffer,u32,u32)GL(void,glBufferData,u32,long,const void*,u32)
GL(void,glGenVertexArrays,i32,u32*)GL(void,glBindVertexArray,u32)GL(void,glEnableVertexAttribArray,u32)GL(void,glVertexAttribPointer,u32,i32,u32,u8,i32,const void*)GL(void,glVertexAttribDivisor,u32,u32)GL(void,glVertexAttrib4f,u32,float,float,float,float)
GL(void,glDrawElements,u32,i32,u32,const void*)GL(void,glDrawElementsInstanced,u32,i32,u32,const void*,i32)GL(void,glDrawArraysInstanced,u32,i32,i32,i32)GL(void,glGenTextures,i32,u32*)GL(void,glActiveTexture,u32)GL(void,glBindTexture,u32,u32)
GL(void,glTexImage2D,u32,i32,i32,i32,i32,i32,u32,u32,const void*)GL(void,glTexParameteri,u32,u32,i32)GL(void,glGenerateMipmap,u32)GL(void,glViewport,i32,i32,i32,i32)GL(void,glClearColor,float,float,float,float)GL(void,glClear,u32)GL(void,glEnable,u32)GL(void,glDisable,u32)GL(void,glDepthMask,u8)GL(void,glBlendFunc,u32,u32)
#ifdef __cplusplus
}
#endif
enum{G_ARRAY=0x8892,G_ELEM=0x8893,G_STATIC=0x88E4,G_STREAM=0x88E0,G_FLOAT=0x1406,G_BYTE=0x1400,G_UBYTE=0x1401,G_SHORT=0x1402,G_USHORT=0x1403,G_TRI=4,G_STRIP=5,G_TEX=0x0DE1,G_DEPTH=0x0B71,G_CULL=0x0B44,G_BLEND=0x0BE2};
