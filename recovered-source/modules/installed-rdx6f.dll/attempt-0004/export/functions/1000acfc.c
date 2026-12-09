/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000acfc gap_routine_1000acfc
 * Signature and identifiers may be inferred. Body: 1000acfc-1000ad2c
 * Decompiler message: 
 */

undefined4 gap_routine_1000acfc(int param_1)

{
  int *piVar1;
  int iVar2;
  
  iVar2 = 0;
  piVar1 = &DAT_10020a08;
  do {
    if (param_1 == *piVar1) break;
    piVar1 = piVar1 + 2;
    iVar2 = iVar2 + 1;
  } while (piVar1 < &DAT_10020a98);
  if (param_1 == (&DAT_10020a08)[iVar2 * 2]) {
    return *(undefined4 *)(iVar2 * 8 + 0x10020a0c);
  }
  return 0;
}

