/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1000ed12 FUN_1000ed12
 * Signature and identifiers may be inferred. Body: 1000ed12-1000ed3f
 * Decompiler message: 
 */

int __cdecl FUN_1000ed12(int *param_1)

{
  int iVar1;
  
  iVar1 = FUN_1000ed40(param_1);
  if (iVar1 != 0) {
    return -1;
  }
  if ((*(byte *)((int)param_1 + 0xd) & 0x40) != 0) {
    iVar1 = FUN_1001089a(param_1[4]);
    return -(uint)(iVar1 != 0);
  }
  return 0;
}

