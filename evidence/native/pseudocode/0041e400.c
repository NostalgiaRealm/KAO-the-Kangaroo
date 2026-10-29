// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0041e400

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0041e400(undefined4 *param_1)

{
  uint uVar1;
  int iVar2;
  undefined4 local_4c;
  float local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined1 local_34 [12];
  undefined1 local_28 [12];
  undefined1 local_1c [28];
  
  if (*(char *)(param_1 + 0x18) == '@') {
    thunk_FUN_0041de70(param_1);
    return;
  }
  if (0 < DAT_004daad0) {
    uVar1 = thunk_FUN_0043c500(*param_1,param_1[0xc]);
    thunk_FUN_0043c540(*param_1,local_28,local_34,param_1[0xc],(uint)param_1[0xd] % uVar1);
    local_40 = param_1[2];
    local_3c = param_1[3];
    local_38 = param_1[4];
    iVar2 = thunk_FUN_00444d60(&local_40,local_1c,0,0);
    if (iVar2 != 0) {
      local_48 = DAT_00578d28 + _DAT_004c7134;
      local_4c = DAT_00578d24;
      local_44 = DAT_00578d2c;
      iVar2 = thunk_FUN_00407a60(local_28,local_34,&local_40,&local_4c,
                                 (float)param_1[9] + (float)_DAT_004c7258);
      if (iVar2 != 0) {
        *(undefined1 *)(param_1 + 0x18) = 0x40;
        param_1[0x98] = local_3c;
        param_1[0x99] = 0x40000000;
        param_1[0x9a] = 0;
        param_1[0x96] = 0x96;
        param_1[0x93] = 0;
      }
    }
  }
  return;
}


