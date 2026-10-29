/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043a23c FUN_0043a23c
 * Signature and identifiers may be inferred. Body: 0043a23c-0043a424
 * Decompiler message: 
 */

void FUN_0043a23c(ushort param_1,int *param_2)

{
  uint uVar1;
  uint uVar2;
  byte bVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 *local_10;
  undefined4 *local_c;
  undefined4 uStack_8;
  
  puStack_1c = &stack0xfffffffc;
  local_c = (undefined4 *)0x0;
  local_10 = (undefined4 *)0x0;
  uStack_8 = (uint)param_1 << 0x10;
  uVar2 = uStack_8;
  puStack_20 = &LAB_0043a425;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  uStack_8._2_1_ = (byte)param_1;
  uVar1 = (uint)uStack_8._2_1_;
  uStack_8 = uVar2;
  if (uStack_8._2_1_ < 0x2d) {
    if (uVar1 - 8 < 2) {
      uVar2 = (uint)uStack_8._2_1_;
      puStack_1c = &stack0xfffffffc;
      FUN_00403b80((int *)&local_c,*(int *)(&DAT_0047b824 + uVar2 * 4));
      goto LAB_0043a3b1;
    }
    if (uVar1 == 0xd) {
      puStack_1c = &stack0xfffffffc;
      FUN_00403b80((int *)&local_c,DAT_0047b850);
      goto LAB_0043a3b1;
    }
    if (uVar1 == 0x1b) {
      puStack_1c = &stack0xfffffffc;
      FUN_00403b80((int *)&local_c,DAT_0047b84c);
      goto LAB_0043a3b1;
    }
    if (uVar1 - 0x20 < 9) {
      bVar3 = uStack_8._2_1_ + 4;
      puStack_1c = &stack0xfffffffc;
      FUN_00403b80((int *)&local_c,*(int *)(&DAT_0047b7c4 + (uint)bVar3 * 4));
      goto LAB_0043a3b1;
    }
  }
  else if (uStack_8._2_1_ < 0x41) {
    if (uVar1 - 0x2d < 2) {
      bVar3 = uStack_8._2_1_ + 0xd;
      puStack_1c = &stack0xfffffffc;
      FUN_00403b80((int *)&local_c,(int)(&PTR_s_crHandPoint_0047b790)[bVar3]);
      goto LAB_0043a3b1;
    }
    if (uVar1 - 0x30 < 10) {
      uVar2 = (uint)uStack_8._2_1_;
      puStack_1c = &stack0xfffffffc;
      FUN_00403c90((int *)&local_c,uVar2);
      goto LAB_0043a3b1;
    }
  }
  else {
    if (uVar1 - 0x41 < 0x1a) {
      uVar2 = (uint)uStack_8._2_1_;
      FUN_00403c90((int *)&local_c,uVar2);
      goto LAB_0043a3b1;
    }
    if (uVar1 - 0x60 < 10) {
      uVar2 = (uint)uStack_8._2_1_;
      puStack_1c = &stack0xfffffffc;
      FUN_00403c90((int *)&local_c,uVar2 - 0x30);
      goto LAB_0043a3b1;
    }
    if (uVar1 - 0x70 < 0x18) {
      uVar2 = (uint)uStack_8._2_1_;
      puStack_1c = &stack0xfffffffc;
      FUN_004082f8(uVar2 - 0x6f,(int *)&local_10);
      FUN_00403db4((int *)&local_c,(undefined4 *)&DAT_0043a43c,local_10);
      goto LAB_0043a3b1;
    }
  }
  puStack_1c = &stack0xfffffffc;
  FUN_0043a1e8(param_1,(int *)&local_c);
LAB_0043a3b1:
  if (local_c == (undefined4 *)0x0) {
    FUN_00403ae8(param_2);
  }
  else {
    FUN_00403ae8(param_2);
    if ((uStack_8 & 0x20000000) != 0) {
      FUN_00403d70(param_2,DAT_0047b880);
    }
    if ((uStack_8 & 0x40000000) != 0) {
      FUN_00403d70(param_2,DAT_0047b884);
    }
    if ((uStack_8 & 0x80000000) != 0) {
      FUN_00403d70(param_2,DAT_0047b888);
    }
    FUN_00403d70(param_2,local_c);
  }
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_0043a42c;
  puStack_20 = (undefined1 *)0x43a424;
  FUN_00403b0c((int *)&local_10,2);
  return;
}

