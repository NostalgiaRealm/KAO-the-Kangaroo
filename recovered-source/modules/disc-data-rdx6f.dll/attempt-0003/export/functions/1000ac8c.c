/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1000ac8c gap_routine_1000ac8c
 * Signature and identifiers may be inferred. Body: 1000ac8c-1000acbc
 * Decompiler message: 
 */

undefined4 gap_routine_1000ac8c(int param_1)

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

