/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004064e4 KERNEL32.DLL::GetProfileStringA
 * Signature and identifiers may be inferred. Body: 004064e4-004064e9
 * Decompiler message: 
 */

DWORD __stdcall
GetProfileStringA(LPCSTR lpAppName,LPCSTR lpKeyName,LPCSTR lpDefault,LPSTR lpReturnedString,
                 DWORD nSize)

{
  DWORD DVar1;
  
                    /* WARNING: Could not recover jumptable at 0x004064e4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  DVar1 = GetProfileStringA(lpAppName,lpKeyName,lpDefault,lpReturnedString,nSize);
  return DVar1;
}

