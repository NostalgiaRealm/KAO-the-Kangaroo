/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041bfd8 FUN_0041bfd8
 * Signature and identifiers may be inferred. Body: 0041bfd8-0041c08f;0041c0b7-0041c0c6
 * Decompiler message: 
 */

void FUN_0041bfd8(int *param_1,int *param_2)

{
  undefined4 uVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_ffffff84;
  undefined4 uStack_70;
  undefined1 *puStack_6c;
  undefined4 local_5c [21];
  int *local_8;
  
  local_8 = param_1;
  if (param_2 != (int *)0x0) {
    uVar1 = FUN_00402fbc(param_2,(int)&PTR_FUN_00416038);
    if ((char)uVar1 == '\0') {
      FUN_0040fe70(local_8,param_2);
      return;
    }
  }
  puStack_6c = (undefined1 *)0x41c008;
  EnterCriticalSection((LPCRITICAL_SECTION)&DAT_0047d668);
  puStack_6c = &LAB_0041c090;
  uStack_70 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_70;
  if (param_2 == (int *)0x0) {
    FUN_00402abc(local_5c,0x54,0);
    in_stack_ffffff84 = 0;
    FUN_0041c974((int)local_8,0,0,(int *)0x0,0,local_5c);
  }
  else {
    FUN_0041b494(param_2[8]);
    FUN_0041b498((int *)local_8[8]);
    local_8[8] = param_2[8];
    *(undefined1 *)((int)local_8 + 0x19) = *(undefined1 *)((int)param_2 + 0x19);
    local_8[0xb] = param_2[0xb];
    *(char *)(local_8 + 0xc) = (char)param_2[0xc];
  }
  *in_FS_OFFSET = in_stack_ffffff84;
  LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_0047d668);
  return;
}

