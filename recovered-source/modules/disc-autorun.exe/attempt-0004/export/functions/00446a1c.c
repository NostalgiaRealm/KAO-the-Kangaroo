/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00446a1c reviewed_launcher_00446a1c
 * Signature and identifiers may be inferred. Body: 00446a1c-00446ab5
 * Decompiler message: 
 */

void reviewed_launcher_00446a1c(int param_1,int param_2)

{
  int iVar1;
  SHORT SVar2;
  undefined4 uVar3;
  
  SVar2 = GetKeyState(0x12);
  if (-1 < SVar2) {
    if (*(short *)(param_2 + 4) == 9) {
      SVar2 = GetKeyState(0x11);
      if (-1 < SVar2) {
        uVar3 = 1;
        SVar2 = GetKeyState(0x10);
        func_0x004328b8(param_1,*(undefined4 *)(param_1 + 0x208),-1 < SVar2,uVar3);
        *(undefined4 *)(param_2 + 0xc) = 1;
        return;
      }
    }
    else if ((ushort)(*(short *)(param_2 + 4) - 0x25U) < 4) {
      iVar1 = *(int *)(param_1 + 0x208);
      if (iVar1 == 0) {
        return;
      }
      if ((*(short *)(param_2 + 4) == 0x27) || (*(short *)(param_2 + 4) == 0x28)) {
        uVar3 = 1;
      }
      else {
        uVar3 = 0;
      }
      func_0x004328b8(*(undefined4 *)(iVar1 + 0x24),iVar1,uVar3,0);
      *(undefined4 *)(param_2 + 0xc) = 1;
      return;
    }
  }
  FUN_004318b4(param_1,param_2);
  return;
}

