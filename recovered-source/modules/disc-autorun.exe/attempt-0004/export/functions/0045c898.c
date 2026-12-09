/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045c898 FUN_0045c898
 * Signature and identifiers may be inferred. Body: 0045c898-0045c9dd
 * Decompiler message: 
 */

void FUN_0045c898(int *param_1)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar2 = *(int *)((int)param_1 + 0x196);
  if (*(int *)(iVar2 + 8) == 0) {
    if ((param_1[0x14] != 0) && (param_1[0x21] == 0)) {
      if ((param_1[0x16] == 0) || (param_1[0x1a] == 0)) {
        if (param_1[0x18] == 0) {
          *(undefined4 *)(*param_1 + 0x14) = 0x2d;
          (**(code **)*param_1)();
        }
        else {
          *(undefined4 *)((int)param_1 + 0x1be) = *(undefined4 *)(iVar2 + 0x14);
        }
      }
      else {
        *(undefined4 *)((int)param_1 + 0x1be) = *(undefined4 *)(iVar2 + 0x18);
        *(undefined4 *)(iVar2 + 8) = 1;
      }
    }
    (*(code *)**(undefined4 **)((int)param_1 + 0x1b2))();
    (**(code **)(*(int *)((int)param_1 + 0x19e) + 8))();
    if (param_1[0x10] == 0) {
      if (*(int *)(iVar2 + 0x10) == 0) {
        (*(code *)**(undefined4 **)((int)param_1 + 0x1ba))();
      }
      (*(code *)**(undefined4 **)((int)param_1 + 0x1b6))();
      if (param_1[0x14] != 0) {
        (*(code *)**(undefined4 **)((int)param_1 + 0x1be))(param_1,*(undefined4 *)(iVar2 + 8));
      }
      uVar3 = 3;
      if (*(int *)(iVar2 + 8) == 0) {
        uVar3 = 0;
      }
      (*(code *)**(undefined4 **)((int)param_1 + 0x1a2))(param_1,uVar3);
      (*(code *)**(undefined4 **)((int)param_1 + 0x19a))(param_1,0);
    }
  }
  else {
    *(undefined4 *)(iVar2 + 8) = 0;
    (*(code *)**(undefined4 **)((int)param_1 + 0x1be))(param_1,0);
    (*(code *)**(undefined4 **)((int)param_1 + 0x1a2))(param_1,2);
    (*(code *)**(undefined4 **)((int)param_1 + 0x19a))(param_1,2);
  }
  if (param_1[2] != 0) {
    *(undefined4 *)(param_1[2] + 0xc) = *(undefined4 *)(iVar2 + 0xc);
    iVar1 = 2;
    if (*(int *)(iVar2 + 8) == 0) {
      iVar1 = 1;
    }
    *(int *)(param_1[2] + 0x10) = iVar1 + *(int *)(iVar2 + 0xc);
    if ((param_1[0xf] != 0) && (*(int *)(*(int *)((int)param_1 + 0x1a6) + 0x14) == 0)) {
      iVar2 = 2;
      if (param_1[0x1a] == 0) {
        iVar2 = 1;
      }
      *(int *)(param_1[2] + 0x10) = *(int *)(param_1[2] + 0x10) + iVar2;
    }
  }
  return;
}

