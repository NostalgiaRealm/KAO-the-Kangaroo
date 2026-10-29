/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100060b0 FUN_100060b0
 * Signature and identifiers may be inferred. Body: 100060b0-1000616e
 * Decompiler message: 
 */

int __cdecl FUN_100060b0(int param_1,int param_2,undefined4 param_3,int param_4)

{
  int *piVar1;
  void *pvVar2;
  int iVar3;
  
  iVar3 = 1;
  piVar1 = &DAT_10031f78;
  do {
    if (*piVar1 == 0) {
      if (param_4 != 0) {
        pvVar2 = _malloc(param_1 * param_2);
        *(void **)(&DAT_10031d38 + iVar3 * 0x234) = pvVar2;
        pvVar2 = _malloc(0x400);
        *(void **)(&DAT_10031d3c + iVar3 * 0x234) = pvVar2;
        (&DAT_10031d44)[iVar3 * 0x8d] = 1;
        return iVar3;
      }
      pvVar2 = _malloc(param_1 * param_2 * 4);
      *(void **)(&DAT_10031d38 + iVar3 * 0x234) = pvVar2;
      *(undefined4 *)(&DAT_10031d3c + iVar3 * 0x234) = 0;
      (&DAT_10031d44)[iVar3 * 0x8d] = 1;
      return iVar3;
    }
    piVar1 = piVar1 + 0x8d;
    iVar3 = iVar3 + 1;
  } while (piVar1 < &DAT_100bed44);
  (**(code **)(DAT_100de130 + 0xc))(s_rdx6__Internal_Error__Texture_ta_1001e590);
  return 0;
}

