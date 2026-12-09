/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000ad9f gap_routine_1000ad9f
 * Signature and identifiers may be inferred. Body: 1000ad9f-1000adc9
 * Decompiler message: 
 */

void gap_routine_1000ad9f(void)

{
  int iVar1;
  uint *puVar2;
  int *piVar3;
  void *extraout_ECX;
  
  piVar3 = (int *)func_0x1000d56a();
  iVar1 = *piVar3;
  FUN_10007672(extraout_ECX);
  if ((iVar1 != 0) && (puVar2 = *(uint **)(iVar1 + 4), (*puVar2 & 0x10008) != 0)) {
    puVar2[8] = 0;
    puVar2[9] = 0xffff;
  }
  return;
}

