/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045a8cc FUN_0045a8cc
 * Signature and identifiers may be inferred. Body: 0045a8cc-0045aab0
 * Decompiler message: 
 */

void FUN_0045a8cc(int *param_1)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar1 = param_1[8];
  if (iVar1 == 1) {
    param_1[9] = 1;
    param_1[10] = 1;
  }
  else if (iVar1 == 3) {
    if (param_1[0x45] == 0) {
      if (*(int *)((int)param_1 + 0x11d) == 0) {
        piVar2 = (int *)param_1[0x35];
        iVar1 = *piVar2;
        iVar3 = piVar2[0x15];
        iVar4 = piVar2[0x2a];
        if (((iVar1 == 1) && (iVar3 == 2)) && (iVar4 == 3)) {
          param_1[9] = 3;
        }
        else if (((iVar1 == 0x52) && (iVar3 == 0x47)) && (iVar4 == 0x42)) {
          param_1[9] = 2;
        }
        else {
          iVar5 = *param_1;
          *(int *)(iVar5 + 0x18) = iVar1;
          *(int *)(iVar5 + 0x1c) = iVar3;
          *(int *)(iVar5 + 0x20) = iVar4;
          *(undefined4 *)(*param_1 + 0x14) = 0x6b;
          (**(code **)(*param_1 + 4))(param_1,1);
          param_1[9] = 3;
        }
      }
      else if (*(char *)((int)param_1 + 0x121) == '\0') {
        param_1[9] = 2;
      }
      else if (*(char *)((int)param_1 + 0x121) == '\x01') {
        param_1[9] = 3;
      }
      else {
        iVar1 = *param_1;
        *(undefined4 *)(iVar1 + 0x14) = 0x6e;
        *(uint *)(iVar1 + 0x18) = (uint)*(byte *)((int)param_1 + 0x121);
        (**(code **)(*param_1 + 4))(param_1,0xffffffff);
        param_1[9] = 3;
      }
    }
    else {
      param_1[9] = 3;
    }
    param_1[10] = 2;
  }
  else if (iVar1 == 4) {
    if (*(int *)((int)param_1 + 0x11d) == 0) {
      param_1[9] = 4;
    }
    else if (*(char *)((int)param_1 + 0x121) == '\0') {
      param_1[9] = 4;
    }
    else if (*(char *)((int)param_1 + 0x121) == '\x02') {
      param_1[9] = 5;
    }
    else {
      iVar1 = *param_1;
      *(undefined4 *)(iVar1 + 0x14) = 0x6e;
      *(uint *)(iVar1 + 0x18) = (uint)*(byte *)((int)param_1 + 0x121);
      (**(code **)(*param_1 + 4))(param_1,0xffffffff);
      param_1[9] = 5;
    }
    param_1[10] = 4;
  }
  else {
    param_1[9] = 0;
    param_1[10] = 0;
  }
  param_1[0xb] = 1;
  param_1[0xc] = 1;
  param_1[0xd] = 0;
  param_1[0xe] = 0x3ff00000;
  param_1[0xf] = 0;
  param_1[0x10] = 0;
  param_1[0x11] = 0;
  param_1[0x12] = 1;
  param_1[0x13] = 1;
  param_1[0x14] = 0;
  param_1[0x15] = 2;
  param_1[0x16] = 1;
  param_1[0x17] = 0x100;
  param_1[0x21] = 0;
  param_1[0x18] = 0;
  param_1[0x19] = 0;
  param_1[0x1a] = 0;
  return;
}

