/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041ef44 WINSPOOL.DRV::EnumPrintersA
 * Signature and identifiers may be inferred. Body: 0041ef44-0041ef49
 * Decompiler message: 
 */

BOOL __stdcall
EnumPrintersA(DWORD Flags,LPSTR Name,DWORD Level,LPBYTE pPrinterEnum,DWORD cbBuf,LPDWORD pcbNeeded,
             LPDWORD pcReturned)

{
  BOOL BVar1;
  
                    /* WARNING: Could not recover jumptable at 0x0041ef44. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  BVar1 = EnumPrintersA(Flags,Name,Level,pPrinterEnum,cbBuf,pcbNeeded,pcReturned);
  return BVar1;
}

