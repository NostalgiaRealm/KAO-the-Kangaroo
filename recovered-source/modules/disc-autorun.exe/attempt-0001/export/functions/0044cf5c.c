/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044cf5c FUN_0044cf5c
 * Signature and identifiers may be inferred. Body: 0044cf5c-0044d04d;0044d066-0044d1e2
 * Decompiler message: 
 */

void FUN_0044cf5c(int *param_1)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_ECX_03;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  undefined4 extraout_EDX_03;
  undefined1 *puVar5;
  undefined1 *puVar6;
  undefined1 *puVar7;
  undefined4 local_20 [4];
  undefined4 local_10;
  undefined4 local_c;
  int *local_8;
  
  puVar5 = &stack0xfffffffc;
  puVar6 = &stack0xfffffffc;
  puVar7 = &stack0xfffffffc;
  piVar1 = (int *)param_1[0x48];
  local_8 = param_1;
  if ((*(byte *)(param_1 + 8) & 0x10) != 0) {
    if (*(char *)((int)param_1 + 0x129) == '\x06') {
      FUN_00417470((int *)piVar1[4],2);
      FUN_00417454((int *)piVar1[4],CONCAT31((int3)((uint)extraout_EDX >> 8),0xe),extraout_ECX);
      FUN_00417394((int *)piVar1[4],0xffd8ce);
      FUN_00417794((int *)piVar1[5],'\x01');
      iVar3 = FUN_0042bd20(local_8);
      iVar4 = FUN_0042bd64(local_8);
      FUN_00417b58(piVar1,0,0,iVar4,iVar3);
      return;
    }
    FUN_00417470((int *)piVar1[4],0);
    FUN_00417454((int *)piVar1[4],CONCAT31((int3)((uint)extraout_EDX_00 >> 8),4),extraout_ECX_00);
    FUN_00417394((int *)piVar1[4],0);
    FUN_00417794((int *)piVar1[5],'\0');
  }
  FUN_004174a0((int *)piVar1[4],1);
  if ((char)local_8[0x4a] == '\0') {
    local_c = 0x80000010;
    local_10 = 0x80000014;
  }
  else {
    local_c = 0x80000014;
    local_10 = 0x80000010;
  }
  uVar2 = local_c;
  switch(*(undefined1 *)((int)local_8 + 0x129)) {
  case 0:
    FUN_0040ede8(0,0,local_8[0xe] + -1,local_20,local_8[0xf] + -1);
    FUN_0044ce2c(local_20,extraout_EDX_01,extraout_ECX_01,(int)puVar5);
    break;
  case 1:
    local_c = local_10;
    FUN_0040ede8(1,1,local_8[0xe] + -1,local_20,local_8[0xf] + -1);
    FUN_0044ce2c(local_20,extraout_EDX_02,extraout_ECX_02,(int)puVar6);
    local_10 = uVar2;
    local_c = uVar2;
    FUN_0040ede8(0,0,local_8[0xe] + -2,local_20,local_8[0xf] + -2);
    FUN_0044ce2c(local_20,extraout_EDX_03,extraout_ECX_03,(int)puVar7);
    break;
  case 2:
    FUN_0044cf1c(local_c,0,0,0,local_8[0xe],(int)&stack0xfffffffc);
    FUN_0044cf1c(local_10,0,1,1,local_8[0xe],(int)&stack0xfffffffc);
    break;
  case 3:
    FUN_0044cf1c(local_c,0,local_8[0xf] + -2,local_8[0xf] + -2,local_8[0xe],(int)&stack0xfffffffc);
    FUN_0044cf1c(local_10,0,local_8[0xf] + -1,local_8[0xf] + -1,local_8[0xe],(int)&stack0xfffffffc);
    break;
  case 4:
    FUN_0044cf1c(local_c,0,0,local_8[0xf],0,(int)&stack0xfffffffc);
    FUN_0044cf1c(local_10,1,0,local_8[0xf],1,(int)&stack0xfffffffc);
    break;
  case 5:
    FUN_0044cf1c(local_c,local_8[0xe] + -2,0,local_8[0xf],local_8[0xe] + -2,(int)&stack0xfffffffc);
    FUN_0044cf1c(local_10,local_8[0xe] + -1,0,local_8[0xf],local_8[0xe] + -1,(int)&stack0xfffffffc);
  }
  return;
}

