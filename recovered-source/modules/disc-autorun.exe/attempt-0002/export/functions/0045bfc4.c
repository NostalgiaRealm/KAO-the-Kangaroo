/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045bfc4 FUN_0045bfc4
 * Signature and identifiers may be inferred. Body: 0045bfc4-0045c089
 * Decompiler message: 
 */

undefined4 FUN_0045bfc4(int *param_1)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  
  if (param_1[4] == 0xca) {
    FUN_0045ca68(param_1);
    if (param_1[0xf] != 0) {
      param_1[4] = 0xcf;
      return 1;
    }
    param_1[4] = 0xcb;
  }
  if (param_1[4] == 0xcb) {
    if (*(int *)(*(int *)((int)param_1 + 0x1a6) + 0x10) != 0) {
      while( true ) {
        if (param_1[2] != 0) {
          (**(code **)param_1[2])();
        }
        iVar2 = (*(code *)**(undefined4 **)((int)param_1 + 0x1a6))();
        if (iVar2 == 0) {
          return 0;
        }
        if (iVar2 == 2) break;
        if ((param_1[2] != 0) && ((iVar2 == 3 || (iVar2 == 1)))) {
          iVar2 = param_1[2];
          piVar1 = (int *)(iVar2 + 4);
          *piVar1 = *piVar1 + 1;
          if (*(int *)(param_1[2] + 8) <= *(int *)(iVar2 + 4)) {
            piVar1 = (int *)(param_1[2] + 8);
            *piVar1 = *piVar1 + *(int *)((int)param_1 + 0x132);
          }
        }
      }
    }
    param_1[0x25] = param_1[0x23];
  }
  else if (param_1[4] != 0xcc) {
    iVar2 = *param_1;
    *(undefined4 *)(iVar2 + 0x14) = 0x12;
    *(int *)(iVar2 + 0x18) = param_1[4];
    (**(code **)*param_1)();
  }
  uVar3 = FUN_0045c08c((int)param_1);
  return uVar3;
}

