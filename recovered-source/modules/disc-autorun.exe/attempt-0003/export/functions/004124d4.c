/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004124d4 FUN_004124d4
 * Signature and identifiers may be inferred. Body: 004124d4-0041250d
 * Decompiler message: 
 */

void FUN_004124d4(int param_1)

{
  int iVar1;
  int *piVar2;
  
  iVar1 = (**(code **)(**(int **)(param_1 + 4) + 4))
                    (*(int **)(param_1 + 4),*(undefined4 *)(param_1 + 8),
                     *(undefined4 *)(param_1 + 0xc));
  *(int *)(param_1 + 0x14) = iVar1;
  if (iVar1 == 0) {
    piVar2 = FUN_0040b130((int *)&DAT_0040de58,'\x01',(undefined4 *)PTR_PTR_0047cd60);
    FUN_0040359c(piVar2);
  }
  *(undefined4 *)(param_1 + 0x10) = 0;
  return;
}

