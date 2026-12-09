/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0047a4e8 entry
 * Signature and identifiers may be inferred. Body: 0047a4e8-0047a6bf
 * Decompiler message: 
 */

void entry(void)

{
  undefined *puVar1;
  undefined4 *puVar2;
  bool bVar3;
  char cVar4;
  undefined4 uVar5;
  int iVar6;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 *unaff_EBX;
  undefined4 *in_FS_OFFSET;
  uint *local_28;
  undefined4 *local_24;
  undefined *local_20;
  undefined4 *local_1c;
  undefined1 *local_18;
  
  iVar6 = 4;
  do {
    iVar6 = iVar6 + -1;
  } while (iVar6 != 0);
  local_18 = (undefined1 *)0x47a503;
  FUN_00406360(&DAT_0047a318);
  puVar1 = PTR_DAT_0047cc8c;
  local_1c = (undefined4 *)&LAB_0047a6c0;
  local_20 = (undefined *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_20;
  local_24 = (undefined4 *)0x47a51c;
  local_18 = &stack0xfffffffc;
  bVar3 = FUN_0047a2a4();
  if (bVar3) goto LAB_0047a6a5;
  local_24 = (undefined4 *)0x47a529;
  uVar5 = FUN_0047a2cc();
  if ((char)uVar5 != '\0') goto LAB_0047a6a5;
  local_24 = (undefined4 *)0x47a538;
  FUN_0044a314();
  local_24 = (undefined4 *)0x47a544;
  FUN_00449f18(*(int *)puVar1,(uint *)"KAO the Kangaroo");
  local_24 = (undefined4 *)0x47a54c;
  FUN_00479d64(&stack0xffffffec);
  local_24 = (undefined4 *)0x47a559;
  FUN_00403b3c((int *)&DAT_0048e638,unaff_EBX);
  if (DAT_0048e638 == (undefined4 *)0x0) {
LAB_0047a585:
    bVar3 = true;
  }
  else {
    local_24 = (undefined4 *)0x47a575;
    FUN_00403db4((int *)&local_18,DAT_0048e638,(undefined4 *)"kao.bin");
    local_24 = (undefined4 *)0x47a57d;
    uVar5 = FUN_004084b4(local_18);
    if ((char)uVar5 == '\0') goto LAB_0047a585;
    bVar3 = false;
  }
  if (bVar3) {
    local_24 = (undefined4 *)0x47a59e;
    FUN_0044a32c(*(int *)puVar1,(int)&PTR_reviewed_launcher_00432eb8_00472598,
                 (undefined4 *)PTR_DAT_0047cb10);
    local_24 = (undefined4 *)0x47a5b1;
    FUN_0044a32c(*(int *)puVar1,(int)&PTR_reviewed_launcher_00432eb8_004723d8,
                 (undefined4 *)PTR_DAT_0047cb9c);
    local_24 = (undefined4 *)0x47a5b8;
    FUN_0044a3ac(*(int *)puVar1);
  }
  else {
    local_24 = (undefined4 *)0x47a5c7;
    FUN_0044a874(*(undefined4 *)puVar1,(int *)&local_20);
    local_24 = (undefined4 *)0x47a5d2;
    FUN_00408584(local_20,(int *)&local_1c);
    local_24 = local_1c;
    local_28 = (uint *)0x47a5de;
    FUN_0047a0ac((int *)&local_24);
    puVar2 = local_24;
    local_24 = (undefined4 *)0x47a5e7;
    cVar4 = FUN_00458f78(puVar2,puVar2);
    if (cVar4 == '\0') {
      local_24 = (undefined4 *)0x47a5f5;
      FUN_0044e604((uint *)"File not found!!! (data/launcher.lng) !");
      local_24 = (undefined4 *)0x47a5fc;
      FUN_0044a460();
    }
    local_24 = (undefined4 *)0x47a60f;
    FUN_0044a32c(*(int *)puVar1,(int)&PTR_reviewed_launcher_00432eb8_00472cd8,
                 (undefined4 *)PTR_DAT_0047c9cc);
    local_24 = (undefined4 *)0x47a622;
    FUN_0044a32c(*(int *)puVar1,(int)&PTR_reviewed_launcher_00432eb8_004723d8,
                 (undefined4 *)PTR_DAT_0047cb9c);
    local_24 = (undefined4 *)0x47a62f;
    FUN_00459094(0x47a734,&local_28);
    local_24 = (undefined4 *)0x47a63c;
    FUN_00403d70((int *)&local_28,(undefined4 *)&DAT_0047a744);
    local_24 = (undefined4 *)0x47a651;
    FUN_0042c2ec(*(int *)(*(int *)PTR_DAT_0047cb9c + 0x2d0),local_28);
    local_24 = (undefined4 *)0x47a65d;
    FUN_004472d8(*(int **)PTR_DAT_0047cb9c,extraout_EDX,extraout_ECX);
    local_24 = (undefined4 *)0x47a66c;
    (**(code **)(**(int **)PTR_DAT_0047cb9c + 0x80))();
    local_24 = (undefined4 *)0x47a67f;
    FUN_0044a32c(*(int *)puVar1,(int)&PTR_reviewed_launcher_00432eb8_00475480,
                 (undefined4 *)PTR_DAT_0047cde4);
    local_24 = (undefined4 *)0x47a692;
    FUN_0044a32c(*(int *)puVar1,(int)&PTR_reviewed_launcher_00432eb8_00471f68,
                 (undefined4 *)PTR_DAT_0047ccf0);
    local_24 = (undefined4 *)0x47a69e;
    FUN_004472d0(*(int **)PTR_DAT_0047cb9c,extraout_EDX_00,extraout_ECX_00);
    local_24 = (undefined4 *)0x47a6a5;
    FUN_0044a3ac(*(int *)puVar1);
  }
LAB_0047a6a5:
  *in_FS_OFFSET = local_20;
  local_18 = &DAT_0047a6c7;
  local_1c = (undefined4 *)0x47a6bf;
  FUN_00403b0c((int *)&local_28,6);
  return;
}

