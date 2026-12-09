/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00417c9c FUN_00417c9c
 * Signature and identifiers may be inferred. Body: 00417c9c-00417d39
 * Decompiler message: 
 */

void FUN_00417c9c(int *param_1,LONG *param_2,int param_3,undefined *param_4,int param_5)

{
  undefined4 uVar1;
  LONG LVar2;
  UINT c;
  LPCSTR lpString;
  int iVar3;
  RECT *pRVar4;
  UINT options;
  INT *lpDx;
  RECT local_18;
  int local_8;
  
  pRVar4 = &local_18;
  for (iVar3 = 4; iVar3 != 0; iVar3 = iVar3 + -1) {
    pRVar4->left = *param_2;
    param_2 = param_2 + 1;
    pRVar4 = (RECT *)&pRVar4->top;
  }
  local_8 = param_3;
  (**(code **)(*param_1 + 0x10))();
  FUN_00417ff8(param_1,0xb);
  options = param_1[0x15] | 4;
  uVar1 = FUN_0041778c(param_1[5]);
  if ((char)uVar1 != '\x01') {
    options = options + 2;
  }
  if ((*(byte *)(param_1 + 0x15) & 0x80) != 0) {
    uVar1 = FUN_00417be4(param_1);
    if ((char)uVar1 == '\x01') {
      LVar2 = FUN_00417d84(param_1,param_4);
      local_8 = local_8 + LVar2 + 1;
    }
  }
  lpDx = (INT *)0x0;
  c = FUN_00403d68((int)param_4);
  lpString = FUN_00403f2c(param_4);
  ExtTextOutA((HDC)param_1[1],local_8,param_5,options,&local_18,lpString,c,lpDx);
  (**(code **)(*param_1 + 0xc))();
  return;
}

