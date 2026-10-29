/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 1000f3f0 FID_conflict:__atodbl
 * Signature and identifiers may be inferred. Body: 1000f3f0-1000f424
 * Decompiler message: 
 */

/* Library Function - Multiple Matches With Different Base Names
    __atodbl
    __atoflt
   
   Library: Visual Studio 1998 Release */

int __cdecl FID_conflict___atodbl(_CRT_FLOAT *_Result,char *_Str)

{
  INTRNCVT_STATUS IVar1;
  undefined4 local_10;
  _LDBL12 local_c;
  
  FUN_1000fb70((undefined2 *)&local_c,&local_10,_Str,0,0,0);
  IVar1 = FID_conflict___ld12tod(&local_c,(_CRT_DOUBLE *)_Result);
  return IVar1;
}

