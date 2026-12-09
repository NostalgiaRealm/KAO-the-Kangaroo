/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042c09c reviewed_launcher_0042c09c
 * Signature and identifiers may be inferred. Body: 0042c09c-0042c131
 * Decompiler message: 
 */

void reviewed_launcher_0042c09c(int *param_1,uint *param_2)

{
  int *piVar1;
  bool bVar2;
  undefined1 *puVar3;
  undefined4 uVar4;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar5;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  uint *puStack_c;
  uint *puStack_8;
  
  puStack_1c = &stack0xfffffffc;
  puStack_c = (uint *)0x0;
  puStack_20 = &LAB_0042c132;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  puVar3 = &stack0xfffffffc;
  puStack_8 = param_2;
  if (((*(byte *)(param_1 + 0x10) & 0x20) != 0) &&
     (uVar5 = (*(byte *)(param_1 + 8) & 1) == 0, puVar3 = &stack0xfffffffc, (bool)uVar5)) {
    FUN_0042c2bc((int)param_1,(int *)&puStack_c);
    FUN_00403e78((uint *)param_1[2],puStack_c);
    puVar3 = puStack_1c;
    if ((bool)uVar5) {
      piVar1 = (int *)param_1[1];
      if (piVar1 != (int *)0x0) {
        uVar4 = FUN_00402fbc(piVar1,(int)&PTR_FUN_00428278);
        if (((char)uVar4 != '\0') && (puVar3 = puStack_1c, (*(byte *)(piVar1 + 8) & 1) != 0))
        goto LAB_0042c0fe;
      }
      bVar2 = true;
      goto LAB_0042c104;
    }
  }
LAB_0042c0fe:
  puStack_1c = puVar3;
  bVar2 = false;
LAB_0042c104:
  FUN_00414838(param_1,puStack_8);
  if (bVar2) {
    FUN_0042c2ec((int)param_1,puStack_8);
  }
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_0042c139;
  puStack_20 = (undefined1 *)0x42c131;
  FUN_00403ae8((int *)&puStack_c);
  return;
}

