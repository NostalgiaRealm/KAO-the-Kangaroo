/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000fd4a FUN_1000fd4a
 * Signature and identifiers may be inferred. Body: 1000fd4a-1000fec6
 * Decompiler message: 
 */

undefined4 __thiscall FUN_1000fd4a(void *this,char *param_1,undefined2 *param_2,int param_3)

{
  int iVar1;
  uint uVar2;
  BOOL BVar3;
  void *extraout_ECX;
  void *extraout_ECX_00;
  
  if (DAT_100deddc == (code *)0x0) {
    iVar1 = FUN_1001047b();
    this = extraout_ECX;
    if (iVar1 == 0) {
      DAT_100deddc = FUN_100104b1;
    }
    else {
      DAT_100deddc = GetLocaleInfoA_exref;
    }
  }
  if (param_1 != (char *)0x0) {
    DAT_100dedcc = param_1;
    if (*param_1 != '\0') {
      FUN_1000fec7(this,0x10021910,0x40,(byte *)&DAT_100dedcc);
      this = extraout_ECX_00;
    }
    DAT_100dedd0 = param_1 + 0x40;
    if ((DAT_100dedd0 != (char *)0x0) && (*DAT_100dedd0 != '\0')) {
      FUN_1000fec7(this,0x10021858,0x16,(byte *)&DAT_100dedd0);
    }
    DAT_100dedd4 = 0;
    if ((DAT_100dedcc != (char *)0x0) && (*DAT_100dedcc != '\0')) {
      if ((DAT_100dedd0 == (char *)0x0) || (*DAT_100dedd0 == '\0')) {
        FUN_100101aa();
      }
      else {
        FUN_1000ff1f();
      }
      goto LAB_1000fe07;
    }
    if ((DAT_100dedd0 != (char *)0x0) && (*DAT_100dedd0 != '\0')) {
      FUN_100102bd();
      goto LAB_1000fe07;
    }
  }
  FUN_1001037a();
LAB_1000fe07:
  if ((((DAT_100dedd4 == 0) || (uVar2 = FUN_10010394((byte *)(param_1 + 0x80)), uVar2 == 0)) ||
      (BVar3 = IsValidCodePage(uVar2 & 0xffff), BVar3 == 0)) ||
     (BVar3 = IsValidLocale(DAT_100dedbc,1), BVar3 == 0)) {
    return 0;
  }
  if (param_2 != (undefined2 *)0x0) {
    *param_2 = (undefined2)DAT_100dedbc;
    param_2[1] = (undefined2)DAT_100dedd8;
    param_2[2] = (short)uVar2;
  }
  if (param_3 != 0) {
    iVar1 = (*DAT_100deddc)(DAT_100dedbc,0x1001,param_3,0x40);
    if (iVar1 == 0) {
      return 0;
    }
    iVar1 = (*DAT_100deddc)(DAT_100dedd8,0x1002,param_3 + 0x40,0x40);
    if (iVar1 == 0) {
      return 0;
    }
    FUN_100118a8(uVar2,(char *)(param_3 + 0x80),10);
  }
  return 1;
}

