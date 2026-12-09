/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045ab20 FUN_0045ab20
 * Signature and identifiers may be inferred. Body: 0045ab20-0045ab3f;0045ab5f-0045abc8
 * Decompiler message: 
 */

int FUN_0045ab20(int *param_1)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  switch(param_1[4]) {
  case 200:
    (**(code **)(*(int *)((int)param_1 + 0x1a6) + 4))();
    (**(code **)(param_1[5] + 8))();
    param_1[4] = 0xc9;
  case 0xc9:
    iVar2 = (*(code *)**(undefined4 **)((int)param_1 + 0x1a6))();
    if (iVar2 == 1) {
      FUN_0045a8cc(param_1);
      param_1[4] = 0xca;
    }
    break;
  case 0xca:
    iVar2 = 1;
    break;
  case 0xcb:
  case 0xcc:
  case 0xcd:
  case 0xce:
  case 0xcf:
  case 0xd0:
  case 0xd2:
    iVar2 = (*(code *)**(undefined4 **)((int)param_1 + 0x1a6))();
    break;
  default:
    iVar1 = *param_1;
    *(undefined4 *)(iVar1 + 0x14) = 0x12;
    *(int *)(iVar1 + 0x18) = param_1[4];
    (**(code **)*param_1)();
  }
  return iVar2;
}

