/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004458bc FUN_004458bc
 * Signature and identifiers may be inferred. Body: 004458bc-00445963
 * Decompiler message: 
 */

void FUN_004458bc(int *param_1,int *param_2,undefined4 param_3)

{
  undefined1 *puVar1;
  char cVar2;
  int *piVar3;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 uVar4;
  undefined4 extraout_EDX_02;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 *local_8;
  
  puStack_18 = &stack0xfffffffc;
  local_8 = (undefined4 *)0x0;
  puStack_1c = &LAB_00445964;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  if (param_2 == (int *)param_1[0x82]) goto LAB_0044594e;
  uVar4 = 0;
  puVar1 = &stack0xfffffffc;
  if (param_2 == (int *)0x0) goto LAB_00445927;
  puVar1 = &stack0xfffffffc;
  if (param_1 == param_2) {
LAB_00445906:
    puStack_18 = puVar1;
    FUN_0040545c((undefined4 *)PTR_PTR_0047cd40,(int *)&local_8);
    piVar3 = FUN_0040b074((int *)&DAT_0040e188,'\x01',local_8);
    FUN_0040359c(piVar3);
    param_3 = extraout_ECX_01;
    uVar4 = extraout_EDX_01;
    puVar1 = puStack_18;
  }
  else {
    piVar3 = FUN_00441ec4(param_2);
    puVar1 = puStack_18;
    if (param_1 != piVar3) goto LAB_00445906;
    param_3 = extraout_ECX;
    uVar4 = extraout_EDX;
    if ((*(byte *)(param_1 + 8) & 1) == 0) {
      cVar2 = FUN_00403020(param_2,extraout_EDX,extraout_ECX);
      param_3 = extraout_ECX_00;
      uVar4 = extraout_EDX_00;
      puVar1 = puStack_18;
      if (cVar2 == '\0') goto LAB_00445906;
    }
  }
LAB_00445927:
  puStack_18 = puVar1;
  param_1[0x82] = (int)param_2;
  if ((*(byte *)(param_1 + 8) & 1) == 0) {
    if (*(char *)((int)param_1 + 0x216) != '\0') {
      FUN_00445c74(param_1);
      param_3 = extraout_ECX_02;
      uVar4 = extraout_EDX_02;
    }
    FUN_00403020(param_1,uVar4,param_3);
  }
LAB_0044594e:
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_0044596b;
  puStack_1c = (undefined1 *)0x445963;
  FUN_00403ae8((int *)&local_8);
  return;
}

