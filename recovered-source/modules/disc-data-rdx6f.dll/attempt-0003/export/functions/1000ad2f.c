/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1000ad2f gap_routine_1000ad2f
 * Signature and identifiers may be inferred. Body: 1000ad2f-1000ad59
 * Decompiler message: 
 */

void gap_routine_1000ad2f(void)

{
  int iVar1;
  uint *puVar2;
  int *piVar3;
  void *extraout_ECX;
  
  piVar3 = (int *)func_0x1000d4fa();
  iVar1 = *piVar3;
  FUN_10007602(extraout_ECX);
  if ((iVar1 != 0) && (puVar2 = *(uint **)(iVar1 + 4), (*puVar2 & 0x10008) != 0)) {
    puVar2[8] = 0;
    puVar2[9] = 0xffff;
  }
  return;
}

