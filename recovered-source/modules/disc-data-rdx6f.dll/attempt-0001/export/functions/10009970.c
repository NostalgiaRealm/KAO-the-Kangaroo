/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 10009970 FUN_10009970
 * Signature and identifiers may be inferred. Body: 10009970-100099b4
 * Decompiler message: 
 */

void __cdecl FUN_10009970(int param_1,int param_2,byte *param_3)

{
  int *piVar1;
  
  piVar1 = (int *)(param_1 + 0x18 + (param_2 - *(int *)(param_1 + 0x10) >> 0xc) * 8);
  *piVar1 = *piVar1 + (uint)*param_3;
  *param_3 = 0;
  piVar1[1] = 0xf1;
  if ((*piVar1 == 0xf0) && (DAT_100deb70 = DAT_100deb70 + 1, DAT_100deb70 == 0x20)) {
    FUN_10009857(0x10);
  }
  return;
}

