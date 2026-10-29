/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00417c10 FUN_00417c10
 * Signature and identifiers may be inferred. Body: 00417c10-00417c97
 * Decompiler message: 
 */

void FUN_00417c10(int *param_1,int param_2,int param_3,undefined *param_4)

{
  undefined4 uVar1;
  LONG LVar2;
  UINT c;
  LPCSTR lpString;
  INT *lpDx;
  
  (**(code **)(*param_1 + 0x10))();
  FUN_00417ff8(param_1,0xb);
  uVar1 = FUN_00417be4(param_1);
  if ((char)uVar1 == '\x01') {
    LVar2 = FUN_00417d84(param_1,param_4);
    param_2 = param_2 + LVar2 + 1;
  }
  lpDx = (INT *)0x0;
  c = FUN_00403d68((int)param_4);
  lpString = FUN_00403f2c(param_4);
  ExtTextOutA((HDC)param_1[1],param_2,param_3,param_1[0x15],(RECT *)0x0,lpString,c,lpDx);
  LVar2 = FUN_00417d84(param_1,param_4);
  FUN_00417af4(param_1,LVar2 + param_2,param_3);
  (**(code **)(*param_1 + 0xc))();
  return;
}

