/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044f8ac FUN_0044f8ac
 * Signature and identifiers may be inferred. Body: 0044f8ac-0044f91e
 * Decompiler message: 
 */

DWORD FUN_0044f8ac(int param_1,undefined *param_2,LPBYTE param_3,undefined1 *param_4,DWORD param_5)

{
  DWORD DVar1;
  LPCSTR lpValueName;
  LSTATUS LVar2;
  undefined4 uVar3;
  LPDWORD lpReserved;
  DWORD *lpType;
  DWORD *lpcbData;
  undefined *local_10;
  undefined1 local_c;
  DWORD local_8;
  
  local_8 = 0;
  lpcbData = &param_5;
  lpType = &local_8;
  lpReserved = (LPDWORD)0x0;
  lpValueName = FUN_00403f2c(param_2);
  LVar2 = RegQueryValueExA(*(HKEY *)(param_1 + 4),lpValueName,lpReserved,lpType,param_3,lpcbData);
  if (LVar2 != 0) {
    local_c = 0xb;
    local_10 = param_2;
    uVar3 = FUN_0040b16c((int)&DAT_0044f4b0,'\x01',(undefined4 *)PTR_PTR_0047cdf4,0,&local_10);
    FUN_0040359c(uVar3);
  }
  DVar1 = param_5;
  uVar3 = FUN_0044f56c(local_8);
  *param_4 = (char)uVar3;
  return DVar1;
}

