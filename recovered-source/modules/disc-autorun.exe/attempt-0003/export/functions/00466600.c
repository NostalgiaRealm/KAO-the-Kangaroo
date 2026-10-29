/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00466600 FUN_00466600
 * Signature and identifiers may be inferred. Body: 00466600-0046660e;00466627-00466673
 * Decompiler message: 
 */

void FUN_00466600(int *param_1)

{
  switch(param_1[9]) {
  case 0:
    FUN_00466674(param_1,0);
    return;
  case 1:
    FUN_00466674(param_1,1);
    return;
  case 2:
    FUN_00466674(param_1,3);
    return;
  case 3:
    FUN_00466674(param_1,3);
    return;
  case 4:
    FUN_00466674(param_1,4);
    return;
  case 5:
    FUN_00466674(param_1,5);
    return;
  default:
    *(undefined4 *)(*param_1 + 0x14) = 7;
    (**(code **)*param_1)();
    return;
  }
}

