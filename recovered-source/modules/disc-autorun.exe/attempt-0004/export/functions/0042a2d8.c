/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042a2d8 FUN_0042a2d8
 * Signature and identifiers may be inferred. Body: 0042a2d8-0042a324
 * Decompiler message: 
 */

int * FUN_0042a2d8(POINT *param_1,int *param_2,char param_3,int *param_4)

{
  HWND pHVar1;
  int *piVar2;
  int iVar3;
  undefined4 extraout_EDX;
  
  if (param_3 == '\0') {
    pHVar1 = FUN_0042a2ac(param_1);
    *param_2 = (int)pHVar1;
    piVar2 = (int *)FUN_0042a230((HWND)*param_2,CONCAT31((int3)((uint)extraout_EDX >> 8),5),
                                 DAT_0047d75c,&param_1->x,0);
  }
  else {
    piVar2 = FUN_0042a084(&param_1->x,param_4);
    if (piVar2 != (int *)0x0) {
      iVar3 = FUN_00432394(piVar2);
      *param_2 = iVar3;
    }
  }
  return piVar2;
}

