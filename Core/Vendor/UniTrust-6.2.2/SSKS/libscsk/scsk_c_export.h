#ifndef _SCSK_C_EXPORT_H
#define _SCSK_C_EXPORT_H

/*Function definition*/
#ifdef __cplusplus
extern "C" {
#endif  

long SCSK_C_SetConfig(
    unsigned char* path
);

long SCSK_C_GetVersion(
	unsigned int *ouiVersion
);

long SCSK_C_Dob64tohex(
	unsigned char* inB64,
	unsigned char** oHex,
	unsigned int* oHexLen
);

long SCSK_C_Dohex2b64(
	unsigned char* inHex,
	unsigned long inHexLen,
	unsigned char** oB64
);

long SCSK_C_b64tohex(
	unsigned char* inB64,
	unsigned char* oHex,
	unsigned int* oHexLen
);

long SCSK_C_hex2b64(
	unsigned char* inHex,
	unsigned long inHexLen,
	unsigned char* oB64
);

void SCSK_C_WriteFile(
	char* filename,
	unsigned char* buf,
	unsigned long length
);

int SCSK_C_ReadFile(
	char* filename,
	unsigned char* buf,
	unsigned int *length
);

int SCSK_C_HttpPost(
	unsigned char *host,
	unsigned int port,
	unsigned char *url,
	const unsigned char *data,
	unsigned int dsize,
	unsigned char *buff,
	unsigned int* bsize
);

int SCSK_C_HttpsPost(
	unsigned char *host,
	unsigned int port,
	unsigned char *url,
	const unsigned char *data,
	unsigned int dsize,
	unsigned char *buff,
	unsigned int* bsize
);

long SCSK_C_MALLOC_FREE(void *in_ptr);

long SCSK_C_GenSM2keyPair(
    unsigned char *oucPrikeyBlob,
    unsigned int *uiPrikeyBlobLen,
    unsigned char *oucPubkeyBlob,
    unsigned int *uiPubkeyBlobLen
);

long SCSK_C_HashDataWithAlgID(
	unsigned int algID,
	unsigned char* inHex,
	unsigned int inHexLen,
	unsigned char *oHash,
	unsigned int *oHashLen
);

long SCSK_C_DoSymEncryptWithAlgID(
	unsigned int algID,
	unsigned char* inHex,
	unsigned int inHexLen,
	unsigned char* symKey,
	unsigned int symKeyLen,
	unsigned char *oEnc,
	unsigned int *oEncLen
);

long SCSK_C_DoSymDecryptWithAlgID(
	unsigned int algID,
	unsigned char* inHex,
	unsigned int inHexLen,
	unsigned char* symKey,
	unsigned int symKeyLen,
	unsigned char *oDec,
	unsigned int *oDecLen
);

long SCSK_C_VerifySm2SignWithCert(
	unsigned char *userCert,
	unsigned int userCertLen,
	unsigned char *inData,
	unsigned int inDataLen,
	unsigned char *signData,
	unsigned int signDataLen
);

long SCSK_C_VerifyRsaSignWithCert(
	unsigned char *userCert,
	unsigned int userCertLen,
	unsigned char *inData,
	unsigned int inDataLen,
	unsigned char *signData,
	unsigned int signDataLen,
	unsigned int uiHashAlgID
);

long SCSK_C_VerifySignWithCert(
	unsigned char *userCert,
	unsigned int userCertLen,
	unsigned char *inData,
	unsigned int inDataLen,
	unsigned char *signData,
	unsigned int signDataLen,
	unsigned int uiHashAlgID
);

long SCSK_C_DoRsaAsmEncrypteWithCert(
	unsigned char *userCert,
	unsigned int userCertLen,
	unsigned char *inData,
	unsigned int inDataLen,
	unsigned char *encData,
	unsigned int *encDataLen
);

long SCSK_C_GetCertInfoWithItemNo(
	unsigned int itemNo,
	unsigned char *userCert,
	unsigned int userCertLen,	
	unsigned char *info,
	unsigned int *infoLen
);

long SCSK_C_GetSubNameAndIssNameFromCert(
	unsigned char *userCert,
	unsigned int userCertLen,	
	unsigned char *SubName,
	unsigned int *SubNameLen,
	unsigned char *IssName,
	unsigned int *IssNameLen
);

long SCSK_C_GetCertInfoWithOID(
	const char *oid,
	unsigned char *userCert,
	unsigned int userCertLen,	
	unsigned char *info,
	unsigned int *infoLen
);

long SCSK_C_VerifyCertWithCertChain(
	unsigned char *certChain,
	unsigned int certChainLen,
	unsigned char *userCert,
	unsigned int userCertLen,
	unsigned int checkMode
);

long SCSK_C_EncodeEnveloperWithCert(
	unsigned char *userCert,
	unsigned int userCertLen,
	unsigned int symAlgID,
	unsigned char *raw,
	unsigned int rawLen,
	unsigned char *oucEnv,
	unsigned int *ouiEnvLen
);

long SCSK_C_CheckSealType(	
	unsigned char *ucSealInfo,
	unsigned int uiSealInfoLen,
	int *oiSealType
);

long SCSK_C_GetPicFromSMSeal(	
	unsigned char *ucSMSeal,
	unsigned int ucSMSealLen,
	unsigned char *oucPic,
	unsigned int *ouiPicLen
);

long SCSK_C_GetPicFromGBSeal(	
	unsigned char *ucSMSeal,
	unsigned int ucSMSealLen,
	unsigned char *oucPic,
	unsigned int *ouiPicLen
);

//CryptoDevice apis
long SCSK_C_ListPluginDevice(
	unsigned char *oucInfo,
	unsigned int *ouiInfoSize
);

long SCSK_C_ListKeySNDevice(
	unsigned char *oucInfo,
	unsigned int *ouiInfoSize
	);

long SCSK_C_GetDeviceErrStatus(
	unsigned char *oucInfo,
	unsigned int *ouiInfoSize
);

long SCSK_C_Initialize(
	void **oHSE,
	unsigned int uiDevType, 
	const char* pccDevParam, 
	unsigned int uiAppCode
);

long SCSK_C_VerifyUserPin(
	void *hSE,
	unsigned int appType,
	unsigned char *userPin,
	unsigned int* retryCnt
);

long SCSK_C_ChangeUserPin(
	void *hSE,
	unsigned int appType,
	unsigned char *oldPin,
	unsigned char *newPin
);

long SCSK_C_DoRsaSign( 
	void *hSE,
	unsigned char *ucUserPin,
	unsigned char *ucInData,
	unsigned int uiInDataLen,
	unsigned char *ucSignData,
	unsigned int *uiSignDataLen,
	unsigned int uiHashAlgID
);

long SCSK_C_DoRsaSignToPKCS7( 
	void *hSE,
	unsigned char *ucUserPin,
	unsigned char *ucInData,
	unsigned int uiInDataLen,
	unsigned char *ucCert,
	unsigned int uiCenrtLen,
	unsigned char *ucSignData,
	unsigned int *uiSignDataLen,
	unsigned int uiHashAlgID
);

long SCSK_C_DoRsaSignToPKCS7Attr( 
	void *hSE,
	unsigned char *ucUserPin,
	unsigned char *ucInData,
	unsigned int uiInDataLen,
	unsigned char *ucCert,
	unsigned int uiCenrtLen,
	unsigned char *ucSignData,
	unsigned int *uiSignDataLen,
	unsigned int uiHashAlgID,
	unsigned int isHash
	);

long SCSK_C_DoSm2Sign( 
	void *hSE,
	unsigned char *ucUserPin,
	unsigned char *ucInData,
	unsigned int uiInDataLen,
	unsigned char *ucSignData,
	unsigned int *uiSignDataLen 
);

long SCSK_C_DoRsaAsymDecrypte(
	void *hSE, 
	unsigned char *ucUserPin,
	unsigned char *ucInData,
	unsigned int uiInDataLen,
	unsigned int uiInUsage,
	unsigned char *ucDecData,
	unsigned int *uiDecDataLen 
);

long SCSK_C_DecodeEnveloper(
	void *hSE,
	unsigned char *ucUserPin,
	unsigned char *inEnv,
	unsigned int inEnvLen,
	unsigned int inUsage,
	unsigned char *oucDec,
	unsigned int *ouiDecLen
);

long SCSK_C_GetCertificate(
	void *hSE, 
	unsigned int asymid,
	unsigned int usage,
	unsigned char *userCert, 
	unsigned int *userCertLen
);

long SCSK_C_GetCertificateChain(
	void *hSE, 
	unsigned int asymid,
	unsigned char *userCertChain, 
	unsigned int *userCertChainLen
);

long SCSK_C_ResolveCertificateChain(
	unsigned char *userCertChain, 
	unsigned int userCertChainLen,
	unsigned char *userCert, 
	unsigned int *userCertLen
);

long SCSK_C_GetCRL(
	unsigned char *cert,
	unsigned int certLen,
	unsigned char *CRL,
	unsigned int *CRLlen
);

long SCSK_C_GetOCSP(
	unsigned char *cert,
	unsigned int certLen,
	unsigned char *issuserCert,
	unsigned int issuserCertLen,
	unsigned char* OCSP,
	unsigned int* OCSPlen
);

long SCSK_C_GetSealInfo(
	void *hSE, 
	unsigned int type,
	unsigned char *sealInfo, 
	unsigned int *sealInfoLen
);

long SCSK_C_GetPicDetailFromSMSESSignature(
	unsigned char *ucSMSeal,
	unsigned int ucSMSealLen,
	unsigned char *oucPic,
	unsigned int *ouiPicLen,
	unsigned int *ouiSealWidth,
	unsigned int *ouiSealHeight
);

long SCSK_C_GetPicDetailFromGBSESSignature(
	unsigned char *ucSMSeal,
	unsigned int ucSMSealLen,
	unsigned char *oucPic,
	unsigned int *ouiPicLen,
	unsigned int *ouiSealWidth,
	unsigned int *ouiSealHeight
);

long SCSK_C_GetPicDetailFromSMSeal(
	unsigned char *ucSMSeal,
	unsigned int ucSMSealLen,
	unsigned char *oucPic,
	unsigned int *ouiPicLen,
	unsigned int *ouiSealWidth,
	unsigned int *ouiSealHeight
);

long SCSK_C_GetPicDetailFromGBSeal(
	unsigned char *ucSMSeal,
	unsigned int ucSMSealLen,
	unsigned char *oucPic,
	unsigned int *ouiPicLen,
	unsigned int *ouiSealWidth,
	unsigned int *ouiSealHeight
);

long SCSK_C_GetSMSealDetail(
	unsigned char* puchSealData,int iSealDataLen,
	unsigned char* puchSealId,int* piSealIdLen,
	unsigned char* puchVersion,int* piVersionLen,
	unsigned char* puchVenderId,int* piVenderIdLen,
	unsigned char* puchSealType,int* piSealTypeLen,
	unsigned char* puchSealName,int* piSealNameLen,
	unsigned char* puchCertInfo,int* piCertInfoLen,
	unsigned char* puchValidStart,int* piValidStartLen,
	unsigned char* puchValidEnd,int* piValidEndLen,
	unsigned char* puchSignedDate,int* piSignedDateLen,
	unsigned char* puchSignerName,int* piSignerNameLen,
	unsigned char* puchSignMethod,int* piSignMethodLen
);

long SCSK_C_GetGBSealDetail(
	unsigned char* puchSealData,int iSealDataLen,
	unsigned char* puchSealId,int* piSealIdLen,
	unsigned char* puchVersion,int* piVersionLen,
	unsigned char* puchVenderId,int* piVenderIdLen,
	unsigned char* puchSealType,int* piSealTypeLen,
	unsigned char* puchSealName,int* piSealNameLen,
	unsigned char* puchCertInfo,int* piCertInfoLen,
	unsigned char* puchValidStart,int* piValidStartLen,
	unsigned char* puchValidEnd,int* piValidEndLen,
	unsigned char* puchSignedDate,int* piSignedDateLen,
	unsigned char* puchSignerName,int* piSignerNameLen,
	unsigned char* puchSignMethod,int* piSignMethodLen
);

long SCSK_C_GetLicence(
	void *hSE, 
	unsigned char *info, 
	unsigned int *infoLen
);

long SCSK_C_DoDeviceAuth(
	void *hSE,
	unsigned char *authCode,
	unsigned int authCodeLen
);

long SCSK_C_GenRsaPKCS10WithDN(
	void *hSE, 
	const char *DN,
	unsigned int uiModuleLen,
	unsigned int isReset, 
	unsigned char *ucUserPin,
	unsigned char *csr, 
	unsigned int *csrLen
);

long SCSK_C_GenSm2PKCS10WithDN(
	void *hSE, 
	const char *DN, 
	unsigned int isReset, 
	unsigned char *ucUserPin,
	unsigned char *csr, 
	unsigned int *csrLen
);

long SCSK_C_SaveRsaSignCert(	
	void *hSE, 
	unsigned char *ucUserPin,
	unsigned char *ucSignCert,
	unsigned int uiSignCertLen
);

long SCSK_C_SaveSm2SignCert(	
	void *hSE, 
	unsigned char *ucUserPin,
	unsigned char *ucSignCert,
	unsigned int uiSignCertLen
);

long SCSK_C_SaveRsaEncCertAndKey(	
	void *hSE, 
	unsigned char *ucUserPin,
	unsigned int uiSymAlgID,
	unsigned char *ucEncCert,
	unsigned int uiEncCertLen,
	unsigned char *ucEnvelopedKeyBlob,
	unsigned int uiEnvelopedKeyBlobLen
);

long SCSK_C_SaveSm2EncCertAndKey(	
	void *hSE, 
	unsigned char *ucUserPin,
	unsigned char *ucEncCert,
	unsigned int uiEncCertLen,
	unsigned char *ucEnvelopedKeyBlob,
	unsigned int uiEnvelopedKeyBlobLen
);

long SCSK_C_SavaRsaCertChain(	
	void *hSE, 
	unsigned char *ucUserPin,
	unsigned char *ucCertChain,
	unsigned int uiCertChainLen
);

long SCSK_C_SavaSm2CertChain(	
	void *hSE, 
	unsigned char *ucUserPin,
	unsigned char *ucCertChain,
	unsigned int uiCertChainLen
);

long SCSK_C_SetSealInfo(
	void *hSE, 
	unsigned char *ucUserPin,
	const char *keySN,
	unsigned int type,
	unsigned char *ucSealInfo, 
	unsigned int uiSealInfoLen
);

long SCSK_C_SetLicence(
	void *hSE, 
	unsigned char *ucUserPin,
	const char *keySN,
	unsigned char *ucLicence, 
	unsigned int uiLicenceLen
);

long SCSK_C_SetVersion(
	void *hSE, 
	unsigned char *ucUserPin,
	unsigned int uiType,
	unsigned char *ucVersion, 
	unsigned int uiVersionLen
);

// long SCSK_C_ClearCryptoDevice(	
// 	void *hSE,
// 	unsigned char *authCode,
// 	unsigned int authCodeLen
// );

long SCSK_C_InitShecaRsaArea(	
	void *hSE,
	unsigned char *authCode,
	unsigned int authCodeLen,
	unsigned char *ucAdminPin,
	unsigned int uiAdminPinRetryCount,
	unsigned char *ucUserPin,
	unsigned int uiUserPinRetryCount,
	unsigned int uiCreateFileRights
);

long SCSK_C_InitShecaSm2Area(	
	void *hSE,
	unsigned char *authCode,
	unsigned int authCodeLen,
	unsigned char *ucAdminPin,
	unsigned int uiAdminPinRetryCount,
	unsigned char *ucUserPin,
	unsigned int uiUserPinRetryCount,
	unsigned int uiCreateFileRights
);

long SCSK_C_InitShecaStampArea(	
	void *hSE,
	unsigned char *authCode,
	unsigned int authCodeLen,
	unsigned char *ucAdminPin,
	unsigned int uiAdminPinRetryCount,
	unsigned char *ucUserPin,
	unsigned int uiUserPinRetryCount,
	unsigned int uiCreateFileRights
);

long SCSK_C_InitShecaLicenceArea(	
	void *hSE,
	unsigned char *authCode,
	unsigned int authCodeLen,
	unsigned char *ucAdminPin,
	unsigned int uiAdminPinRetryCount,
	unsigned char *ucUserPin,
	unsigned int uiUserPinRetryCount,
	unsigned int uiCreateFileRights
);

long SCSK_C_ChangeDeviceAuthCode(
	void *hSE,
	unsigned char *authCode,
	unsigned int authCodeLen,
	unsigned char *newAuthCode,
	unsigned int newAuthCodeLen
);

long SCSK_C_UnLockUserPinByAdminPin(
	void *hSE,
	unsigned int appID,
	unsigned char *adminPin,
	unsigned int adminPinLen,
	unsigned char *newUserPin,
	unsigned int newUserPinLen
);

long SCSK_C_GenRandomBytes(
	void *hSE,
	unsigned int randomBytesLen,
	unsigned char *oucRandomBytes
);

long SCSK_C_DoSymEncryptWithCryptoDevice(
	void *hSE,
	unsigned int algID,
	unsigned char* inHex,
	unsigned int inHexLen,
	unsigned char* symKey,
	unsigned int symKeyLen,
	unsigned char *oEnc,
	unsigned int *oEncLen
);

long SCSK_C_DoSymDecryptWithCryptoDevice(
	void *hSE,
	unsigned int algID,
	unsigned char* inHex,
	unsigned int inHexLen,
	unsigned char* symKey,
	unsigned int symKeyLen,
	unsigned char *oDec,
	unsigned int *oDecLen
);

long SCSK_C_EncodeRsaShecaEnveloperWithCryptoDevice(
	void *hSE,
	unsigned char *ucCert,
	unsigned int uiCertLen,
	unsigned int uiSymAlgID,
	unsigned char *ucRaw,
	unsigned int uiRawLen,
	unsigned char *oucEnv,
	unsigned int *ouiEnvLen
);

long SCSK_C_EncodeRsaShecaEnveloper(
	unsigned char *ucCert,
	unsigned int uiCertLen,
	unsigned int uiSymAlgID,
	unsigned char *ucRaw,
	unsigned int uiRawLen,
	unsigned char *oucEnv,
	unsigned int *ouiEnvLen
);

long SCSK_C_DecodeRsaShecaEnveloperWithCryptoDevice(
	void *hSE,
	unsigned char *ucUserPin,
	unsigned int uiSymAlgID,
	unsigned char *ucEnv,
	unsigned int uiEnvLen,
	unsigned char *oucDec,
	unsigned int *ouiDecLen
);

long SCSK_C_GetSealSessionPin(
	void* hSE,
	const char* KeySN_,
	unsigned char* ucUserPin_,
	unsigned char* uSealSessionPin_,
	int* uSealSessionPinLen_);

//TODO:
long SCSK_C_Finalize(void *hSE);
//
void startCryptoDeviceMonitor(void* callback);
void stopCryptoDeviceMonitor();


void SCSK_INTERNAL_setLogCallback(void* callback);
//
int SCSK_C_CI(const char* jsonReq, char* jsonRes);
int SCSK_C_IOS_Interface(unsigned char* jsonReq, unsigned char* jsonRes);

//
long SCSK_C_EnumAllInfoInCryptoDevice(	
	void *hSE, 
	unsigned char *info, 
	unsigned int *infoLen
);

long SCSK_C_DelAllAppWithAuthCode(
	void *hSE,
	unsigned char *authCode,
	unsigned int authCodeLen
);

long SCSK_C_DoSM2DecryptWithCryptoDevice(
	void *hSE,
	unsigned char *ucUserPin,
	unsigned int uiUsage,
	unsigned char *ucEccCipherBlob,
	unsigned int uiEccCipherBlobLen,
	unsigned char *oucDec,
	unsigned int *ouiDecLen
);

long SCSK_C_ExportRsaPKCS7_ESSV2_Attr(
	unsigned char *ucInData,
	unsigned int uiInDataLen,
	unsigned char *ucCert,
	unsigned int uiCertLen,
	unsigned char *ucSignData,
	unsigned int *uiSignDataLen
);

long SCSK_C_CombinPKCS7WithESSV2_Attr( 
	unsigned char *ucInData,
	unsigned int uiInDataLen,
	unsigned char *ucCert,
	unsigned int uiCertLen,
	unsigned char *ucSignData,
	unsigned int uiSignDataLen,
	unsigned int uiHashAlgID,
	unsigned char *P7,
	unsigned int *P7len
);

long SCSK_C_ExportRsaPKCS7Attr(
	unsigned char *ucInData,
	unsigned int uiInDataLen,
	unsigned char *ucSignData,
	unsigned int *uiSignDataLen
);

long SCSK_C_CombinPKCS7WithAttr( 
	unsigned char *ucInData,
	unsigned int uiInDataLen,
	unsigned char *ucCert,
	unsigned int uiCertLen,
	unsigned char *ucSignData,
	unsigned int uiSignDataLen,
	unsigned int uiHashAlgID,
	unsigned char *P7,
	unsigned int *P7len
);

long SCSK_C_GetTimeStamp(
	unsigned char* Pkcs7, 
	unsigned int Pkcs7len, 
	unsigned int Hashalg, 
	char* url,
	unsigned char* Output, 
	unsigned int* OutputLen
);

long SCSK_C_GetTimeStampPKCS7(
	unsigned char* uTimeStamp,
	unsigned int TimeStampLen,
	unsigned char* uSignedData,
	unsigned int SignDataLen,
	unsigned char* Output,
	unsigned int* OutputLen
);

long SCSK_C_EnumRSAandSM2andSealInfo(
	void *hSE,
	unsigned int *RsaInfo,
	unsigned int *Sm2Info,
	unsigned int *SealInfo
);

long SCSK_C_GetTBSSignData(
	unsigned int inVersion,
	unsigned char* inSeal,unsigned int inSealLen,
	unsigned char* inTimeInfo,unsigned int inTimeInfoLen,
	unsigned char* inHash,unsigned int inHashLen,
	unsigned char* inPropInfo,unsigned int inPropInfoLen,
	unsigned char* inCert,unsigned int inCertLen,
	const char* inSignAlg,
	unsigned char* TBSSign,unsigned int* TBSSignLen
);

long SCSK_C_GetGBTBSSignData(
	unsigned int inVersion,
	unsigned char* inSeal,unsigned int inSealLen,
	unsigned char* inTimeInfo,unsigned int inTimeInfoLen,
	unsigned char* inHash,unsigned int inHashLen,
	unsigned char* inPropInfo,unsigned int inPropInfoLen,
	unsigned char* TBSSign,unsigned int* TBSSignLen
	);

long SCSK_C_GetSESSignature(
	unsigned char* inTBSSign,unsigned int inTBSSignLen,
	unsigned char* inSign, unsigned int inSignLen,
	unsigned char* SESSignData,unsigned int* SESSignDataLen
);

long SCSK_C_GetGBSESSignature(
	unsigned char* inTBSSign,unsigned int inTBSSignLen,
	unsigned char* inSign, unsigned int inSignLen,
	unsigned char* inCert,unsigned int inCertLen,
	const char* inSignAlg,
	unsigned char* SESSignData,unsigned int* SESSignDataLen
	);

long SCSK_C_VerifySESSignature(
	unsigned char* puchSealData,unsigned int iSealDataLen,
	unsigned char* puchDocProperty,unsigned int iDocPropertyLen,
	unsigned char* puchDigestData,unsigned int iDigestDataLen,
	unsigned char* puchSignMethod,unsigned int iSignMethodLen,
	unsigned char* puchSignDateTime,unsigned int iSignDateTimeLen,
	unsigned char* puchSignValue,unsigned int iSignValueLen,
	unsigned int iOnline
);

long SCSK_C_VerifyGBSESSignature(
	unsigned char* puchSealData,unsigned int iSealDataLen,
	unsigned char* puchDocProperty,unsigned int iDocPropertyLen,
	unsigned char* puchDigestData,unsigned int iDigestDataLen,
	unsigned char* puchSignMethod,unsigned int iSignMethodLen,
	unsigned char* puchSignDateTime,unsigned int iSignDateTimeLen,
	unsigned char* puchSignValue,unsigned int iSignValueLen,
	unsigned int iOnline
);

long SCSK_C_GetCertWithGBSESSignature(
	unsigned char* puchSignValue,unsigned int iSignValueLen,
	unsigned char* ouCert,unsigned int* ouCertLen
);

//for UCM
long SCSK_C_UCM_Initialize(
	void** hSE,
	unsigned char* inLicense,
	unsigned int inLicenseLen,
	unsigned char* inURL,
	unsigned int inURLlen
);

long SCSK_C_UCM_Finalize(void* hSE);

long SCSK_C_UCM_CreateKeyPair(
	void* hSE,
	unsigned char* inPin,
	unsigned int inPinlen,
	unsigned char* ouParm,
	unsigned int* ouParmlen,
	unsigned char* ContainerID,
	unsigned int* ContainerIDlen
);

long SCSK_C_UCM_RSACreateKeyPair(
	void* hSE,
	unsigned char* inPin,
	unsigned int inPinlen,
	unsigned int inModlen,
	unsigned char* ouParm,
	unsigned int* ouParmlen,
	unsigned char* ContainerID,
	unsigned int* ContainerIDlen
);

long SCSK_C_UCM_DoSignature(
	void* hSE,
	unsigned char* inRaw,
	unsigned int inRawlen,
	unsigned char* ouSign,
	unsigned int* ouSignlen
);

long SCSK_C_UCM_RSADoSignature(
	void* hSE,
	unsigned int inAlgID,
	unsigned char* inRaw,
	unsigned int inRawlen,
	unsigned char* ouSign,
	unsigned int* ouSignlen
);

long SCSK_C_UCM_GenCSR(
	void* hSE,
	unsigned char* inDN,
	unsigned int inDNlen,
	unsigned char* ouPkcs10,
	unsigned int* ouPkcs10len
);

long SCSK_C_UCM_RSAGenCSR(
	void* hSE,
	unsigned int inAlgID,
	unsigned char* inDN,
	unsigned int inDNlen,
	unsigned char* ouPkcs10,
	unsigned int* ouPkcs10len
);

long SCSK_C_UCM_SM2Decrypt(
	void* hSE,
	unsigned char* inRaw,
	unsigned int inRawlen,
	unsigned char* ouData,
	unsigned int* ouDatalen
);

long SCSK_C_UCM_ComposeUCMKey(unsigned char* d1,unsigned int nD1Len,
							  unsigned char* pPubKey,unsigned int nPubkeyLen,
							  unsigned char* pPin,unsigned char* devNumber,
							  unsigned char* pUCMKey,unsigned int* nUCMKeyLen);

long SCSK_C_UCM_DecodeEnveloperWithEncPrivateKey(
	void* hSE,
	unsigned char* inEnv,
	unsigned int inEnvlen,
	unsigned char* ouData,
	unsigned int* ouDatalen
);

long SCSK_C_UCM_DecodeEnveloper(
	void* hSE,
	unsigned char* inENVELOPEDKEYBLOB,
	unsigned int inENVELOPEDKEYBLOBlen,
	unsigned char* inEnv,
	unsigned int inEnvlen,
	unsigned char* ouData,
	unsigned int* ouDatalen
);

long SCSK_C_UCM_VerifyUserPin(
	void* hSE,
	unsigned char* inPin,
	unsigned int inPinlen,
	unsigned char* inParm,
	unsigned int inParmlen
);

long SCSK_C_UCM_ChangeUserPin(
	void* hSE,
	unsigned char* inOldPin,
	unsigned int inOldPinlen,
	unsigned char* inNewPin,
	unsigned int inNewPinlen,
	unsigned char* inParm,
	unsigned int* inParmlen
);

long SCSK_C_UCM_GetVersion(unsigned int* ouVersion);

// void test_sm2_genKeyPair();

#ifdef __cplusplus
}
#endif

#endif /* _SCSK_C_EXPORT_H */
