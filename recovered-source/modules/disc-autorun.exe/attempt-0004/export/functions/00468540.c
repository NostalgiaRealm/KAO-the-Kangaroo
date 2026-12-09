/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00468540 FUN_00468540
 * Signature and identifiers may be inferred. Body: 00468540-004685d5
 * Decompiler message: 
 */

void FUN_00468540(int param_1,undefined4 param_2,int *param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  
  iVar1 = *(int *)(param_1 + 0x145);
  while( true ) {
    if (*(uint *)(param_1 + 0xe5) <= *(uint *)(iVar1 + 8)) {
      return;
    }
    if (*(uint *)(iVar1 + 0xc) < 8) {
      (**(code **)(*(int *)(param_1 + 0x149) + 4))
                (param_1,param_2,param_3,8,iVar1 + 0xc,iVar1 + 0x18,param_4);
    }
    if (*(int *)(iVar1 + 0xc) != 8) break;
    iVar2 = (**(code **)(*(int *)(param_1 + 0x14d) + 4))(param_1,iVar1 + 0x18);
    if (iVar2 == 0) {
      if (*(int *)(iVar1 + 0x10) != 0) {
        return;
      }
      *param_3 = *param_3 + -1;
      *(undefined4 *)(iVar1 + 0x10) = 1;
      return;
    }
    if (*(int *)(iVar1 + 0x10) != 0) {
      *param_3 = *param_3 + 1;
      *(undefined4 *)(iVar1 + 0x10) = 0;
    }
    *(undefined4 *)(iVar1 + 0xc) = 0;
    *(int *)(iVar1 + 8) = *(int *)(iVar1 + 8) + 1;
  }
  return;
}

