/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042dc58 FUN_0042dc58
 * Signature and identifiers may be inferred. Body: 0042dc58-0042dcdd
 * Decompiler message: 
 */

int * FUN_0042dc58(int *param_1,undefined4 *param_2)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  int local_1c [4];
  
  piVar3 = local_1c;
  for (iVar2 = 4; iVar2 != 0; iVar2 = iVar2 + -1) {
    *piVar3 = *param_2;
    param_2 = param_2 + 1;
    piVar3 = piVar3 + 1;
  }
  piVar3 = (int *)0x0;
  iVar2 = (**(code **)(*param_1 + 0x54))();
  if (iVar2 != 0) {
    iVar2 = (**(code **)(*param_1 + 0x54))();
    iVar1 = FUN_00402d8c(param_1);
    if (iVar2 != iVar1) {
      iVar2 = (**(code **)(*param_1 + 0x54))();
      piVar3 = (int *)(**(code **)(iVar2 + 0x2c))(iVar2,1,*(undefined4 *)PTR_DAT_0047cc8c);
      FUN_0042bafc(piVar3,local_1c[1]);
      FUN_0042badc(piVar3,local_1c[0]);
      FUN_0042bd38(piVar3,local_1c[2] - local_1c[0]);
      FUN_0042bd7c(piVar3,local_1c[3] - local_1c[1]);
    }
  }
  return piVar3;
}

