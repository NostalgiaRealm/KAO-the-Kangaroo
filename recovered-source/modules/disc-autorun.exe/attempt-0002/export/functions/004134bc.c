/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004134bc FUN_004134bc
 * Signature and identifiers may be inferred. Body: 004134bc-00413518;0041355d-00413747
 * Decompiler message: 
 */

void FUN_004134bc(int *param_1,int *param_2,undefined4 *param_3)

{
  byte *pbVar1;
  undefined1 *puVar2;
  byte bVar3;
  char cVar4;
  int *piVar5;
  int iVar6;
  undefined4 *extraout_ECX;
  uint extraout_ECX_00;
  uint extraout_ECX_01;
  uint extraout_ECX_02;
  undefined4 extraout_ECX_03;
  int *extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  undefined4 extraout_EDX_03;
  undefined4 *in_FS_OFFSET;
  undefined1 *puVar7;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  int local_2c;
  undefined4 *local_28;
  LPCSTR local_24;
  byte *local_20;
  int local_1c;
  int local_18;
  int local_14;
  undefined4 *local_10;
  int *local_c;
  int *local_8;
  
  puStack_34 = &stack0xfffffffc;
  puVar7 = &stack0xfffffffc;
  local_2c = 0;
  local_28 = (undefined4 *)0x0;
  local_24 = (LPCSTR)0x0;
  local_20 = (byte *)0x0;
  local_1c = 0;
  puStack_38 = &LAB_00413748;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  puVar2 = &stack0xfffffffc;
  local_10 = param_3;
  local_c = param_2;
  local_8 = param_1;
  if (param_3[2] == 0) {
    FUN_00412004((undefined4 *)PTR_PTR_0047ccc4);
    param_3 = extraout_ECX;
    param_2 = extraout_EDX;
    puVar2 = puStack_34;
  }
  puStack_34 = puVar2;
  pbVar1 = *(byte **)*local_10;
  switch((uint)*pbVar1) {
  case 1:
    cVar4 = FUN_0041246c((int)local_8,param_2,(uint)param_3);
    if (cVar4 == '\a') {
      FUN_00412d4c((int)local_8,&local_1c,extraout_ECX_00);
      FUN_0041323c(local_c,local_10,local_1c);
    }
    else {
      iVar6 = FUN_00412e4c((int)local_8,extraout_EDX_00,extraout_ECX_00);
      FUN_0040d770(local_c,local_10,iVar6);
    }
    break;
  case 2:
    bVar3 = FUN_00412524((int)local_8,param_2,(uint)param_3);
    FUN_0040d770(local_c,local_10,(uint)bVar3);
    break;
  case 3:
    FUN_00412d4c((int)local_8,(int *)&local_20,(uint)param_3);
    iVar6 = FUN_00412034((char *)pbVar1,local_20);
    FUN_0040d770(local_c,local_10,iVar6);
    break;
  case 4:
    FUN_00412c40((int)local_8,param_2,(uint)param_3);
    FUN_0040d980(local_c,local_10);
    break;
  case 5:
  case 10:
  case 0xb:
    FUN_00413b84((int)local_8,(int *)&local_24,(uint)param_3);
    FUN_0040d954(local_c,local_10,local_24);
    break;
  case 6:
    iVar6 = FUN_00413a68((int)local_8,(int)pbVar1);
    FUN_0040d770(local_c,local_10,iVar6);
    break;
  case 7:
    cVar4 = FUN_0041246c((int)local_8,param_2,(uint)param_3);
    if (cVar4 == '\r') {
      FUN_00413c2c((int)local_8,extraout_EDX_01,extraout_ECX_01);
      FUN_0040d770(local_c,local_10,0);
    }
    else if (cVar4 == '\x0e') {
      FUN_00413c2c((int)local_8,extraout_EDX_01,extraout_ECX_01);
      piVar5 = (int *)FUN_0040d6fc(local_c,local_10);
      FUN_004125a8((int)local_8,piVar5);
    }
    else {
      FUN_00412d4c((int)local_8,(int *)&local_28,extraout_ECX_01);
      FUN_00413284((int)local_c,(int)local_10,local_28,(int)puVar7);
    }
    break;
  case 8:
    cVar4 = FUN_0041246c((int)local_8,param_2,(uint)param_3);
    if (cVar4 == '\r') {
      FUN_00413c2c((int)local_8,extraout_EDX_02,extraout_ECX_02);
      FUN_0040da6c(local_c,(int)local_10,(undefined4 *)&DAT_0047b304);
    }
    else {
      FUN_00412d4c((int)local_8,&local_2c,extraout_ECX_02);
      local_18 = (**(code **)(*local_8 + 0x18))(local_8,local_8[6],local_2c);
      local_14 = local_8[6];
      if (local_18 != 0) {
        FUN_0040da6c(local_c,(int)local_10,&local_18);
      }
    }
    break;
  case 0xc:
    FUN_004132c4((uint)*pbVar1,param_2,param_3,(int)&stack0xfffffffc);
    break;
  case 0x10:
    iVar6 = FUN_00412eb8((int)local_8,param_2,(uint)param_3);
    FUN_0040daa4(local_c,(int)local_10,extraout_ECX_03,iVar6,extraout_EDX_03);
  }
  *in_FS_OFFSET = uStack_3c;
  puStack_34 = &LAB_0041374f;
  puStack_38 = (undefined1 *)0x413747;
  FUN_00403b0c(&local_2c,5);
  return;
}

