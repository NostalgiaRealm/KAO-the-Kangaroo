/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0040545c FUN_0040545c
 * Signature and identifiers may be inferred. Body: 0040545c-004054b1
 * Decompiler message: 
 */

void FUN_0040545c(undefined4 *param_1,int *param_2)

{
  HINSTANCE hInstance;
  uint uVar1;
  UINT uID;
  CHAR *lpBuffer;
  int cchBufferMax;
  CHAR local_408 [1024];
  
  lpBuffer = local_408;
  if (param_1 != (undefined4 *)0x0) {
    if ((int)param_1[1] < 0x10000) {
      cchBufferMax = 0x400;
      uID = param_1[1];
      hInstance = (HINSTANCE)FUN_00404f14(*(int *)*param_1);
      uVar1 = LoadStringA(hInstance,uID,lpBuffer,cchBufferMax);
      FUN_00403bd0(param_2,(undefined4 *)local_408,uVar1);
    }
    else {
      FUN_00403ca0(param_2,(char *)param_1[1]);
    }
  }
  return;
}

