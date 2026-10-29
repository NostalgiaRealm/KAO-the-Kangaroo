/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004132c4 FUN_004132c4
 * Signature and identifiers may be inferred. Body: 004132c4-004132fe;0041334b-004134ae
 * Decompiler message: 
 */

void FUN_004132c4(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  byte bVar1;
  uint uVar2;
  int iVar3;
  int *piVar4;
  uint extraout_ECX;
  undefined4 extraout_EDX;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  OLECHAR *local_1c;
  undefined4 *local_18;
  undefined1 local_14 [16];
  
  puStack_24 = &stack0xfffffffc;
  local_14._8_8_ = (_union_2685)0x0;
  local_14._4_4_ = 0;
  local_14._0_4_ = 0;
  local_18 = (undefined4 *)0x0;
  local_1c = (OLECHAR *)0x0;
  puStack_28 = &LAB_004134af;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  bVar1 = FUN_0041246c(*(int *)(param_4 + -4),param_2,0);
  switch(bVar1) {
  case 0:
  case 0xd:
    uVar2 = FUN_00413c2c(*(int *)(param_4 + -4),extraout_EDX,extraout_ECX);
    if ((char)uVar2 == '\r') {
      FUN_00404890((VARIANTARG *)local_14);
    }
    else {
      FUN_004048d4((VARIANT *)local_14,(VARIANTARG *)PTR_DAT_0047ca20);
    }
    break;
  default:
    piVar4 = FUN_0040b130((int *)&DAT_0040de58,'\x01',(undefined4 *)PTR_PTR_0047cd60);
    FUN_0040359c(piVar4);
    break;
  case 2:
    iVar3 = FUN_00412e4c(*(int *)(param_4 + -4),extraout_EDX,extraout_ECX);
    local_14[8] = (char)iVar3;
    break;
  case 3:
    iVar3 = FUN_00412e4c(*(int *)(param_4 + -4),extraout_EDX,extraout_ECX);
    local_14._8_2_ = (short)iVar3;
    break;
  case 4:
    iVar3 = FUN_00412e4c(*(int *)(param_4 + -4),extraout_EDX,extraout_ECX);
    local_14._8_4_ = iVar3;
    break;
  case 5:
    FUN_00412c40(*(int *)(param_4 + -4),extraout_EDX,extraout_ECX);
    local_14._8_8_ = (undefined8)in_ST0;
    break;
  case 6:
  case 0xc:
    FUN_00413b84(*(int *)(param_4 + -4),(int *)&local_18,extraout_ECX);
    FUN_00404c18((VARIANTARG *)local_14,local_18);
    break;
  case 8:
  case 9:
    uVar2 = FUN_00413c2c(*(int *)(param_4 + -4),extraout_EDX,extraout_ECX);
    local_14._8_2_ = -(ushort)((char)uVar2 == '\t');
    break;
  case 0xf:
    FUN_00412c80(*(int *)(param_4 + -4),extraout_EDX,extraout_ECX);
    local_14._8_4_ = (float)in_ST0;
    break;
  case 0x10:
    FUN_00412cc0(*(int *)(param_4 + -4),extraout_EDX,extraout_ECX);
    local_14._8_8_ = (undefined8)ROUND(in_ST0);
    break;
  case 0x11:
    FUN_00412d0c(*(int *)(param_4 + -4),extraout_EDX,extraout_ECX);
    local_14._8_8_ = (undefined8)in_ST0;
    break;
  case 0x12:
    FUN_00413be4(*(int *)(param_4 + -4),(int *)&local_1c,extraout_ECX);
    FUN_00404c58((VARIANTARG *)local_14,local_1c);
  }
  local_14._0_2_ = *(undefined2 *)(&DAT_0047b30c + (uint)bVar1 * 4);
  FUN_0040da2c(*(int **)(param_4 + -8),*(int *)(param_4 + -0xc),(VARIANTARG *)local_14);
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &LAB_004134b6;
  puStack_28 = (undefined1 *)0x41349e;
  FUN_004041ac(&local_1c);
  puStack_28 = (undefined1 *)0x4134a6;
  FUN_00403ae8((int *)&local_18);
  puStack_28 = (undefined1 *)0x4134ae;
  FUN_00404c8c((VARIANTARG *)local_14);
  return;
}

