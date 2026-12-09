/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0043d7d0 FUN_0043d7d0
 * Signature and identifiers may be inferred. Body: 0043d7d0-0043d800
 * Decompiler message: 
 */

undefined4 FUN_0043d7d0(int param_1)

{
  byte *pbVar1;
  
  pbVar1 = (byte *)(param_1 * 0x200 + DAT_00635744);
  if (((*pbVar1 & 1) == 0) && (*(int *)(pbVar1 + 0x88) != 0)) {
    pbVar1[0x88] = 0;
    pbVar1[0x89] = 0;
    pbVar1[0x8a] = 0;
    pbVar1[0x8b] = 0;
    return 1;
  }
  return 0;
}

