/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043d304 FUN_0043d304
 * Signature and identifiers may be inferred. Body: 0043d304-0043d425
 * Decompiler message: 
 */

void FUN_0043d304(int *param_1,undefined4 param_2,int param_3)

{
  bool bVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar5;
  undefined *puStackY_40;
  uint **ppuVar6;
  int *piVar7;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  int local_14;
  uint *local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_24 = &stack0xfffffffc;
  local_14 = 0;
  local_10 = (uint *)0x0;
  puStack_28 = &LAB_0043d426;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  bVar1 = false;
  local_c = param_3;
  local_8 = param_2;
  iVar2 = FUN_00403d68(*param_1);
  if (0 < iVar2) {
    iVar4 = 1;
    do {
      uVar3 = (uint)*(byte *)(*param_1 + -1 + iVar4);
      if (((byte)PTR_DAT_0047cdd0[(int)uVar3 >> 3] >> (uVar3 & 7) & 1) != 0) {
        bVar1 = true;
        break;
      }
      iVar4 = iVar4 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  if (bVar1) {
    ppuVar6 = &local_10;
    iVar2 = FUN_00403d68(*param_1);
    uVar5 = iVar2 + -2 == 0;
    FUN_00403f70(*param_1,iVar2 + -2,3,(int *)ppuVar6);
    FUN_00403e78(local_10,(uint *)&DAT_0043d43c);
    if ((bool)uVar5) {
      piVar7 = &local_14;
      iVar2 = FUN_00403d68(*param_1);
      FUN_00403f70(*param_1,1,iVar2 - 3,piVar7);
      puStackY_40 = &DAT_0043d460;
      FUN_00403e28(param_1,6);
    }
    else {
      puStackY_40 = &DAT_0043d460;
      FUN_00403e28(param_1,5);
    }
  }
  else if (local_c != 0) {
    FUN_00403ff8((undefined4 *)&DAT_0043d454,param_1,local_c);
  }
  *in_FS_OFFSET = puStackY_40;
  FUN_00403b0c(&local_14,2);
  return;
}

