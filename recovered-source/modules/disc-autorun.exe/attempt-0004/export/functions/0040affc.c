/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0040affc FUN_0040affc
 * Signature and identifiers may be inferred. Body: 0040affc-0040b070
 * Decompiler message: 
 */

void FUN_0040affc(int *param_1,LPCVOID param_2)

{
  undefined *puVar1;
  HINSTANCE hInstance;
  UINT uID;
  CHAR *lpBuffer;
  int cchBufferMax;
  CHAR local_440 [64];
  byte local_400 [1024];
  
  FUN_0040ae74(param_1,param_2,local_400,(byte *)0x400);
  lpBuffer = local_440;
  if (*PTR_DAT_0047cce4 == '\0') {
    cchBufferMax = 0x40;
    uID = *(UINT *)(PTR_PTR_0047cab4 + 4);
    hInstance = (HINSTANCE)FUN_00404f14(DAT_0047d4d8);
    LoadStringA(hInstance,uID,lpBuffer,cchBufferMax);
    MessageBoxA((HWND)0x0,(LPCSTR)local_400,local_440,0x2010);
  }
  else {
    puVar1 = (undefined *)FUN_00405b6c(PTR_DAT_0047cafc,(char *)local_400);
    FUN_00405aef(puVar1);
    FUN_004027d4();
  }
  return;
}

