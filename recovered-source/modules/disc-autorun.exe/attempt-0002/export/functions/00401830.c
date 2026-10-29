/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00401830 FUN_00401830
 * Signature and identifiers may be inferred. Body: 00401830-004018bd
 * Decompiler message: 
 */

void FUN_00401830(int param_1,int *param_2)

{
  int *piVar1;
  uint uVar2;
  int local_18 [2];
  
  uVar2 = param_1 + 0x3fffU & 0xffffc000;
  piVar1 = DAT_0047d464;
  do {
    for (; (int **)piVar1 != &DAT_0047d464; piVar1 = (int *)*piVar1) {
      if ((int)uVar2 <= piVar1[3]) {
        FUN_0040171c(piVar1[2],uVar2,param_2);
        if (*param_2 == 0) {
          return;
        }
        piVar1[2] = piVar1[2] + param_2[1];
        piVar1[3] = piVar1[3] - param_2[1];
        if (piVar1[3] != 0) {
          return;
        }
        FUN_0040146c(piVar1);
        return;
      }
    }
    FUN_00401588(uVar2,param_2);
    if (*param_2 == 0) {
      return;
    }
    FUN_00401484((int *)&DAT_0047d464,param_2,local_18);
    piVar1 = DAT_0047d464;
  } while (local_18[0] != 0);
  FUN_00401664((LPVOID)*param_2,param_2[1],local_18);
  *param_2 = 0;
  return;
}

