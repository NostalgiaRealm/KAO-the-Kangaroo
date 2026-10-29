/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00405320 FUN_00405320
 * Signature and identifiers may be inferred. Body: 00405320-0040537d
 * Decompiler message: 
 */

void FUN_00405320(int param_1)

{
  int *piVar1;
  int *piVar2;
  
  piVar2 = DAT_0047b018;
  if ((DAT_0047b018 != (int *)0x0) && (DAT_0047b018[1] == param_1)) {
    DAT_0047b018 = (int *)*DAT_0047b018;
    FUN_0040271c((int)piVar2);
    return;
  }
  while( true ) {
    if (piVar2 == (int *)0x0) {
      return;
    }
    piVar1 = (int *)*piVar2;
    if ((piVar1 != (int *)0x0) && (piVar1[1] == param_1)) break;
    piVar2 = (int *)*piVar2;
  }
  *piVar2 = *piVar1;
  FUN_0040271c((int)piVar1);
  return;
}

