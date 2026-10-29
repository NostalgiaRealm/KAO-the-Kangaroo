/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00479d64 FUN_00479d64
 * Signature and identifiers may be inferred. Body: 00479d64-00479e8b
 * Decompiler message: 
 */

void FUN_00479d64(undefined4 param_1)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  undefined1 *puVar4;
  undefined4 extraout_ECX;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar5;
  undefined4 uStackY_38;
  char **ppcVar6;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  int local_1c;
  int local_18;
  char *local_14;
  uint *local_10;
  int *local_c;
  undefined4 local_8;
  
  puStack_24 = &stack0xfffffffc;
  local_c = (int *)0x0;
  local_10 = (uint *)0x0;
  local_14 = (char *)0x0;
  local_18 = 0;
  local_1c = 0;
  puStack_28 = &LAB_00479ebc;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  local_8 = param_1;
  FUN_00403b80((int *)&local_10,0x479ed0);
  local_c = FUN_0044f594((int *)&DAT_0044f510,'\x01',extraout_ECX);
  uStackY_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStackY_38;
  FUN_0044f634((int)local_c,(HKEY)0x80000002);
  cVar1 = FUN_0044f698((int)local_c,0x479edc,'\0');
  if (cVar1 != '\0') {
    FUN_0044f834((int)local_c,"UninstallString",(int *)&local_10);
  }
  uVar5 = 1;
  *in_FS_OFFSET = uStackY_38;
  FUN_0044f604((int)local_c);
  FUN_00402e44(local_c);
  FUN_00403e78(local_10,(uint *)&DAT_00479ed0);
  if ((bool)uVar5) {
    FUN_00403ae8((int *)&local_14);
  }
  else {
    iVar2 = FUN_00404054(" -f",(char *)local_10);
    ppcVar6 = &local_14;
    uStackY_38 = 0x479e22;
    uVar3 = FUN_00403d68((int)local_10);
    uStackY_38 = 0x479e2f;
    FUN_00403f70((int)local_10,iVar2 + 3,uVar3,(int *)ppcVar6);
    iVar2 = FUN_00404054("Uninst",local_14);
    if ((local_14 != (char *)0x0) && (*local_14 == '\"')) {
      puVar4 = (undefined1 *)FUN_00403f38((int *)&local_14);
      *puVar4 = 0x20;
    }
    uStackY_38 = 0x479e6b;
    FUN_00403f70((int)local_14,1,iVar2 - 1,&local_1c);
    FUN_00408078(local_1c,&local_18);
    FUN_00403b80((int *)&local_14,local_18);
  }
  return;
}

