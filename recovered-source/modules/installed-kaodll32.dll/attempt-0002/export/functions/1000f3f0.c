/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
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

