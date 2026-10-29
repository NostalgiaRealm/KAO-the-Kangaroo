// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00408430

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00408430(undefined4 *param_1)

{
  uint uVar1;
  int *piVar2;
  uint uVar3;
  undefined4 local_4a4;
  float local_4a0;
  undefined4 local_49c;
  undefined1 local_498 [12];
  undefined1 local_48c [12];
  undefined1 local_480 [16];
  int local_470 [284];
  
  if (((*(char *)(param_1 + 0x18) != '\x05') && (*(char *)(param_1 + 0x18) != -1)) &&
     (param_1[0x7a] != 0)) {
    uVar1 = thunk_FUN_0043c500(*param_1,param_1[0xc]);
    thunk_FUN_0043c540(*param_1,local_48c,local_498,param_1[0xc],(uint)param_1[0xd] % uVar1);
    local_4a4 = param_1[2];
    local_4a0 = (float)param_1[3] + (float)_DAT_004c7128;
    local_49c = param_1[4];
    uVar1 = thunk_FUN_00425240(local_480,8,&local_4a4,0x42000000,1);
    if ((uVar1 != 0) && (uVar3 = 0, uVar1 != 0)) {
      piVar2 = local_470;
      do {
        if ((*(int *)(piVar2[2] + 0x80) != 0) || ((*(byte *)(*piVar2 + 0x19) & 0x10) != 0)) {
          *(undefined1 *)(param_1 + 0x18) = 5;
          param_1[0xab] = 1;
          thunk_FUN_00409560(4,param_1);
          thunk_FUN_00409560(7,param_1);
          return;
        }
        uVar3 = uVar3 + 1;
        piVar2 = piVar2 + 9;
      } while (uVar3 < uVar1);
    }
  }
  return;
}


