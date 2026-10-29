/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004472f0 reviewed_launcher_004472f0
 * Signature and identifiers may be inferred. Body: 004472f0-0044735d
 * Decompiler message: 
 */

void reviewed_launcher_004472f0(int *param_1)

{
  undefined1 *puVar1;
  char cVar2;
  int *piVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  undefined4 *puStack_8;
  
  puStack_10 = &stack0xfffffffc;
  puStack_8 = (undefined4 *)0x0;
  puStack_14 = &LAB_0044735e;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  if (*(char *)((int)param_1 + 0x216) != '\0') goto LAB_00447348;
  puVar1 = &stack0xfffffffc;
  if (*(char *)((int)param_1 + 0x47) == '\0') {
LAB_00447320:
    puStack_10 = puVar1;
    FUN_0040545c((undefined4 *)PTR_PTR_0047cd40,(int *)&puStack_8);
    piVar3 = FUN_0040b074((int *)&DAT_0040e188,'\x01',puStack_8);
    FUN_0040359c(piVar3);
  }
  else {
    cVar2 = (**(code **)(*param_1 + 0x4c))();
    puVar1 = puStack_10;
    if (cVar2 == '\0') goto LAB_00447320;
  }
  FUN_00445c74(param_1);
LAB_00447348:
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_00447365;
  puStack_14 = (undefined1 *)0x44735d;
  FUN_00403ae8((int *)&puStack_8);
  return;
}

