/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00427174 FUN_00427174
 * Signature and identifiers may be inferred. Body: 00427174-004271da
 * Decompiler message: 
 */

void FUN_00427174(void)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  undefined4 uVar4;
  int iVar5;
  int in_stack_00000004;
  
  iVar1 = *(int *)(*(int *)(in_stack_00000004 + -4) + 0x24);
  if (iVar1 != 0) {
    iVar2 = FUN_0042f2fc(iVar1);
    if (-1 < iVar2 + -1) {
      iVar5 = 0;
      do {
        piVar3 = (int *)FUN_0042f2c0(iVar1,iVar5);
        if (piVar3 != *(int **)(in_stack_00000004 + -4)) {
          uVar4 = FUN_00402fbc(piVar3,(int)&PTR_reviewed_launcher_00432eb8_004233a4);
          if ((char)uVar4 != '\0') {
            (**(code **)(*piVar3 + 0xb8))(piVar3,0);
          }
        }
        iVar5 = iVar5 + 1;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
    }
  }
  return;
}

