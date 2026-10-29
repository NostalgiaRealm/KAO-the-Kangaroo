/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 10009801 FUN_10009801
 * Signature and identifiers may be inferred. Body: 10009801-10009856
 * Decompiler message: 
 */

void __cdecl FUN_10009801(undefined **param_1)

{
  VirtualFree(param_1[4],0,0x8000);
  if ((undefined **)PTR_LOOP_10020900 == param_1) {
    PTR_LOOP_10020900 = param_1[1];
  }
  if (param_1 != &PTR_LOOP_1001e8e0) {
    *(undefined **)param_1[1] = *param_1;
    *(undefined **)(*param_1 + 4) = param_1[1];
    HeapFree(DAT_100e06ac,0,param_1);
    return;
  }
  DAT_1001e8f0 = 0xffffffff;
  return;
}

