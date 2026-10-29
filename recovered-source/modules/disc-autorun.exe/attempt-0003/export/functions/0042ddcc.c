/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042ddcc FUN_0042ddcc
 * Signature and identifiers may be inferred. Body: 0042ddcc-0042deb0
 * Decompiler message: 
 */

void FUN_0042ddcc(int *param_1,int *param_2,char param_3)

{
  char cVar1;
  undefined4 uVar2;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 uVar3;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar4;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  uint *local_c;
  int local_8;
  
  puStack_1c = &stack0xfffffffc;
  local_8 = 0;
  local_c = (uint *)0x0;
  puStack_20 = &LAB_0042deb1;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  uVar2 = FUN_00402fbc(param_2,(int)&PTR_reviewed_launcher_0043756c_00436db4);
  if ((char)uVar2 == '\0') goto LAB_0042de96;
  if (param_3 == '\0') {
LAB_0042de2a:
    FUN_0042c2ec((int)param_1,(uint *)param_2[0x15]);
  }
  else {
    FUN_0042c2bc((int)param_1,&local_8);
    uVar4 = local_8 == 0;
    if ((bool)uVar4) goto LAB_0042de2a;
    FUN_0042c2bc((int)param_1,(int *)&local_c);
    FUN_00403e78(local_c,(uint *)param_1[2]);
    if ((bool)uVar4) goto LAB_0042de2a;
  }
  if (param_3 == '\0') {
LAB_0042de43:
    (**(code **)(*param_1 + 0x5c))(param_1,*(undefined1 *)((int)param_2 + 0x59));
    uVar2 = extraout_ECX_00;
    uVar3 = extraout_EDX_00;
  }
  else {
    cVar1 = (**(code **)(*param_1 + 0x4c))();
    uVar2 = extraout_ECX;
    uVar3 = extraout_EDX;
    if (cVar1 == '\x01') goto LAB_0042de43;
  }
  if ((param_3 == '\0') || (param_1[0x1c] == 0)) {
    FUN_00403b3c(param_1 + 0x1c,(undefined4 *)param_2[0x18]);
    uVar2 = extraout_ECX_01;
    uVar3 = extraout_EDX_01;
  }
  if ((param_3 == '\0') || (*(char *)((int)param_1 + 0x47) == '\x01')) {
    FUN_0042c1d4(param_1,CONCAT31((int3)((uint)uVar3 >> 8),*(undefined1 *)((int)param_2 + 0x6a)),
                 uVar2);
  }
  if ((param_3 == '\0') || (*(short *)((int)param_1 + 0x10a) == 0)) {
    param_1[0x42] = param_2[0xc];
    param_1[0x43] = param_2[0xd];
  }
LAB_0042de96:
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_0042deb8;
  puStack_20 = (undefined1 *)0x42deb0;
  FUN_00403b0c((int *)&local_c,2);
  return;
}

