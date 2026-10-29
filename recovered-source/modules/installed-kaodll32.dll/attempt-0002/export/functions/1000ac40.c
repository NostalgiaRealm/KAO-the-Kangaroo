/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
 * Function: 1000ac40 __validdrive
 * Signature and identifiers may be inferred. Body: 1000ac40-1000ac8b
 * Decompiler message: 
 */

/* Library Function - Single Match
    __validdrive
   
   Library: Visual Studio 1998 Release */

int __cdecl __validdrive(uint param_1)

{
  UINT UVar1;
  char local_4 [4];
  
  if (param_1 == 0) {
    return 1;
  }
  local_4[1] = 0x3a;
  local_4[2] = 0x5c;
  local_4[3] = 0;
  local_4[0] = (char)param_1 + '@';
  UVar1 = GetDriveTypeA(local_4);
  if ((UVar1 != 0) && (UVar1 != 1)) {
    return 1;
  }
  return 0;
}

