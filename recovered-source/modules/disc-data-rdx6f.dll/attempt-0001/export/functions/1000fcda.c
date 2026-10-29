/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1000fcda FUN_1000fcda
 * Signature and identifiers may be inferred. Body: 1000fcda-1000fe56
 * Decompiler message: 
 */

undefined4 __thiscall FUN_1000fcda(void *this,char *param_1,undefined2 *param_2,int param_3)

{
  int iVar1;
  uint uVar2;
  BOOL BVar3;
  void *extraout_ECX;
  void *extraout_ECX_00;
  
  if (DAT_100dede4 == (code *)0x0) {
    iVar1 = FUN_1001040b();
    this = extraout_ECX;
    if (iVar1 == 0) {
      DAT_100dede4 = FUN_10010441;
    }
    else {
      DAT_100dede4 = GetLocaleInfoA_exref;
    }
  }
  if (param_1 != (char *)0x0) {
    DAT_100dedd4 = param_1;
    if (*param_1 != '\0') {
      FUN_1000fe57(this,0x10021910,0x40,(byte *)&DAT_100dedd4);
      this = extraout_ECX_00;
    }
    DAT_100dedd8 = param_1 + 0x40;
    if ((DAT_100dedd8 != (char *)0x0) && (*DAT_100dedd8 != '\0')) {
      FUN_1000fe57(this,0x10021858,0x16,(byte *)&DAT_100dedd8);
    }
    DAT_100deddc = 0;
    if ((DAT_100dedd4 != (char *)0x0) && (*DAT_100dedd4 != '\0')) {
      if ((DAT_100dedd8 == (char *)0x0) || (*DAT_100dedd8 == '\0')) {
        FUN_1001013a();
      }
      else {
        FUN_1000feaf();
      }
      goto LAB_1000fd97;
    }
    if ((DAT_100dedd8 != (char *)0x0) && (*DAT_100dedd8 != '\0')) {
      FUN_1001024d();
      goto LAB_1000fd97;
    }
  }
  FUN_1001030a();
LAB_1000fd97:
  if ((((DAT_100deddc == 0) || (uVar2 = FUN_10010324((byte *)(param_1 + 0x80)), uVar2 == 0)) ||
      (BVar3 = IsValidCodePage(uVar2 & 0xffff), BVar3 == 0)) ||
     (BVar3 = IsValidLocale(DAT_100dedc4,1), BVar3 == 0)) {
    return 0;
  }
  if (param_2 != (undefined2 *)0x0) {
    *param_2 = (undefined2)DAT_100dedc4;
    param_2[1] = (undefined2)DAT_100dede0;
    param_2[2] = (short)uVar2;
  }
  if (param_3 != 0) {
    iVar1 = (*DAT_100dede4)(DAT_100dedc4,0x1001,param_3,0x40);
    if (iVar1 == 0) {
      return 0;
    }
    iVar1 = (*DAT_100dede4)(DAT_100dede0,0x1002,param_3 + 0x40,0x40);
    if (iVar1 == 0) {
      return 0;
    }
    FUN_10011838(uVar2,(char *)(param_3 + 0x80),10);
  }
  return 1;
}

