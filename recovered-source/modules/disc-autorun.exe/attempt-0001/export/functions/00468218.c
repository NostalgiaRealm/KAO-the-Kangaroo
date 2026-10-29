/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00468218 FUN_00468218
 * Signature and identifiers may be inferred. Body: 00468218-004683b1
 * Decompiler message: 
 */

void FUN_00468218(int *param_1)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar1 = *(int *)((int)param_1 + 0x141);
  iVar2 = *(int *)(iVar1 + 0x14);
  if (iVar2 == 0) {
    FUN_00467f78(param_1);
    FUN_00468068(param_1);
    if (param_1[0x2a] == 0) {
      (*(code *)**(undefined4 **)((int)param_1 + 0x155))();
      (*(code *)**(undefined4 **)((int)param_1 + 0x159))();
      (*(code *)**(undefined4 **)((int)param_1 + 0x149))(param_1,0);
    }
    (*(code *)**(undefined4 **)((int)param_1 + 0x15d))();
    (*(code *)**(undefined4 **)((int)param_1 + 0x161))(param_1,param_1[0x2c]);
    uVar3 = 3;
    if (*(int *)(iVar1 + 0x1c) < 2) {
      uVar3 = 0;
    }
    (*(code *)**(undefined4 **)((int)param_1 + 0x14d))(param_1,uVar3);
    (*(code *)**(undefined4 **)((int)param_1 + 0x145))(param_1,0);
    if (param_1[0x2c] == 0) {
      *(undefined4 *)(iVar1 + 0xc) = 1;
    }
    else {
      *(undefined4 *)(iVar1 + 0xc) = 0;
    }
  }
  else {
    if (iVar2 == 1) {
      FUN_00467f78(param_1);
      FUN_00468068(param_1);
      if (((*(int *)((int)param_1 + 0x131) != 0) || (*(int *)((int)param_1 + 0x139) == 0)) ||
         (param_1[0x2b] != 0)) {
        (*(code *)**(undefined4 **)((int)param_1 + 0x161))(param_1,1);
        (*(code *)**(undefined4 **)((int)param_1 + 0x14d))(param_1,2);
        *(undefined4 *)(iVar1 + 0xc) = 0;
        goto LAB_0046838c;
      }
      *(undefined4 *)(iVar1 + 0x14) = 2;
      *(int *)(iVar1 + 0x18) = *(int *)(iVar1 + 0x18) + 1;
    }
    else if (iVar2 != 2) {
      *(undefined4 *)(*param_1 + 0x14) = 0x2f;
      (**(code **)*param_1)();
      goto LAB_0046838c;
    }
    if (param_1[0x2c] == 0) {
      FUN_00467f78(param_1);
      FUN_00468068(param_1);
    }
    (*(code *)**(undefined4 **)((int)param_1 + 0x161))(param_1,0);
    (*(code *)**(undefined4 **)((int)param_1 + 0x14d))(param_1,2);
    if (*(int *)(iVar1 + 0x20) == 0) {
      (**(code **)(*(int *)((int)param_1 + 0x151) + 8))();
    }
    (**(code **)(*(int *)((int)param_1 + 0x151) + 0xc))();
    *(undefined4 *)(iVar1 + 0xc) = 0;
  }
LAB_0046838c:
  *(uint *)(iVar1 + 0x10) = (uint)(*(int *)(iVar1 + 0x1c) + -1 == *(int *)(iVar1 + 0x18));
  iVar2 = param_1[2];
  if (iVar2 != 0) {
    *(undefined4 *)(iVar2 + 0xc) = *(undefined4 *)(iVar1 + 0x18);
    *(undefined4 *)(iVar2 + 0x10) = *(undefined4 *)(iVar1 + 0x1c);
  }
  return;
}

