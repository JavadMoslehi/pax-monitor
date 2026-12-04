#include "../Inc/Tlv.h"
#include "hps/hps_mempool.h"
HPS_MEMPOOL_DEFINE(tlv_node_pool, Tlv, 64u)
HPS_BUFFER_POOL_DEFINE(tlv_array_pool, 16u * sizeof(Tlv), 4u)




//====================================================================================================================
static uint16_t getUnsignedShortFromArray(uint8_t inputArray[]) {
    return (uint16_t)((uint16_t)*(inputArray + 1) + (uint16_t)(*inputArray << 8));
}
//==================================================================================================
uint16_t tlv_getTotalLengthOfTlvFromThisUnsignedCharArrayAsTlv(uint8_t inputArray[]) {
	if (!inputArray) {
		return 0;
	}
	return (uint16_t)
		(
		tlv_getLengthOfTagFromThisUnsignedCharArrayAsTlv(inputArray)
		+
		tlv_getLengthOfLengthFromThisUnsignedCharArrayAsTlv(inputArray)
		+
		tlv_getValueOfLengthFromThisUnsignedCharArrayAsTlv(inputArray)
		);
}
uint16_t tlv_getLengthOfTagFromThisUnsignedCharArrayAsTlv(uint8_t inputArray[]) {
    if (!inputArray) {
        return 0;
    }
    return (uint16_t)(((*inputArray & 0x1F) == 0x1F) ? 2 : 1);
}
uint16_t tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(uint8_t inputArray[]) {
    if (!inputArray) {
        return 0;
    }

    if ((*inputArray & 0x1F) != 0x1F) {//tag is 1 byte
        return (uint16_t)(*inputArray);
    }
    return getUnsignedShortFromArray(inputArray);//tag is 2 bytes
}
uint16_t tlv_getLengthOfLengthFromThisUnsignedCharArrayAsTlv(uint8_t inputArray[]) {
	uint8_t*pointer;
    if (!inputArray) {
        return 0;
    }
	pointer = inputArray + tlv_getLengthOfTagFromThisUnsignedCharArrayAsTlv(inputArray);
    if (*pointer & 0x80) {
        return (uint16_t)((*pointer & 0x7F) + 1);
    }
    return 1;
}
uint16_t tlv_getValueOfLengthFromThisUnsignedCharArrayAsTlv(uint8_t inputArray[]) {
	uint8_t* pointer;
    if (inputArray == NULL) {
        return 0;
    }
	pointer = inputArray + tlv_getLengthOfTagFromThisUnsignedCharArrayAsTlv(inputArray);
    if ((*pointer & 0x80) == 0) {
        return *pointer;
    }
    else if (*pointer == 0x81) {
        return *(pointer + 1);
    }
    else if (*pointer == 0x82) {
        return getUnsignedShortFromArray(pointer + 1);
    }
    return 0xFFFF;
}
uint16_t tlv_getLengthOfValueFromThisUnsignedCharArrayAsTlv(uint8_t inputArray[]) {
	return tlv_getValueOfLengthFromThisUnsignedCharArrayAsTlv(inputArray);
}
uint16_t tlv_getValueOfValueFromThisUnsignedCharArrayAsTlv(uint8_t outputValue[], uint16_t* outputValueLength, uint8_t inputArray[]) {
	uint16_t  valueLength = tlv_getValueOfLengthFromThisUnsignedCharArrayAsTlv(inputArray);
	*outputValueLength = valueLength;
	memmove(outputValue, inputArray + tlv_getLengthOfTagFromThisUnsignedCharArrayAsTlv(inputArray) + tlv_getLengthOfLengthFromThisUnsignedCharArrayAsTlv(inputArray), tlv_getValueOfLengthFromThisUnsignedCharArrayAsTlv(inputArray));
	return valueLength;
}
//==================================================================================================
int32_t tlv_howManyTlvsIsExistInUnsignedCharArrayAsTlv(uint8_t inputArray[], int64_t inputArrayLength) {
	int64_t indexOfNextTlv = 0;
	uint16_t  thisTlvLength = 0;
	int32_t tlvNumbers = 0;
	while (indexOfNextTlv < inputArrayLength) {
		thisTlvLength = tlv_getTotalLengthOfTlvFromThisUnsignedCharArrayAsTlv(inputArray + indexOfNextTlv);
		indexOfNextTlv += thisTlvLength;
		tlvNumbers++;
	}
	return tlvNumbers;
}
int64_t tlv_getIndexOfTlvInUnsignedCharArrayAsTlv(uint8_t outputTlv[], uint16_t* outputTlvLength, uint8_t inputArray[], int64_t inputArrayLength, int64_t index) {
	int32_t tlvs = tlv_howManyTlvsIsExistInUnsignedCharArrayAsTlv(inputArray, inputArrayLength);
	int32_t indexOfNextTlv = 0;
	uint16_t thisTlvLength = 0;
	if (0 <= index && index < tlvs) {
		int32_t i;
		for ( i = 0; i < index; i++) {
			thisTlvLength = tlv_getTotalLengthOfTlvFromThisUnsignedCharArrayAsTlv(inputArray + indexOfNextTlv);
			indexOfNextTlv += thisTlvLength;
		}
		memmove(outputTlv, inputArray + indexOfNextTlv, tlv_getTotalLengthOfTlvFromThisUnsignedCharArrayAsTlv(inputArray + indexOfNextTlv));
		*outputTlvLength = tlv_getTotalLengthOfTlvFromThisUnsignedCharArrayAsTlv(inputArray + indexOfNextTlv);
		return index;
	}
	else {
		*outputTlvLength = 0;
		return -1;
	}
}
void tlv_getNextTlvInUnsignedCharArrayAsTlv(uint8_t outputTlvArray[], uint16_t* outputTlvArrayLength, uint8_t inputTlvArray[], int32_t inputTlvArrayLength) {
	if (inputTlvArray == NULL) {
		return;
	}
	uint16_t  currentTlvTotalLength = tlv_getTotalLengthOfTlvFromThisUnsignedCharArrayAsTlv(inputTlvArray);
	uint16_t  nextTlvTotalLength = tlv_getTotalLengthOfTlvFromThisUnsignedCharArrayAsTlv(inputTlvArray + currentTlvTotalLength);
	if (currentTlvTotalLength + nextTlvTotalLength <= inputTlvArrayLength) {
		memmove(outputTlvArray, inputTlvArray + currentTlvTotalLength, nextTlvTotalLength);
		*outputTlvArrayLength = nextTlvTotalLength;
		return;
	}
	else {
		*outputTlvArrayLength = 0;
	}
}
bool tlv_findTagFromThisUnsignedCharArrayAsTlv(uint8_t outputArray[], uint16_t* outputArrayLength, uint8_t inputArray[], int32_t inputArrayLength, uint16_t  searchedTag) {
	int32_t totlaTlvArrays = tlv_howManyTlvsIsExistInUnsignedCharArrayAsTlv(inputArray, inputArrayLength);
	int32_t i;
	for ( i = 0; i < totlaTlvArrays; i++) {
		uint8_t thisOutputArray[TLV_MAXIMUM_LENGTH_OF_VALUE];
		uint16_t thisOutputArrayLength = 0;

		tlv_getIndexOfTlvInUnsignedCharArrayAsTlv(thisOutputArray, &thisOutputArrayLength, inputArray, inputArrayLength, i);
		uint16_t  thisTag = tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(thisOutputArray);

		if (searchedTag == thisTag) {//searchedTag == thisTag
			memmove(outputArray, thisOutputArray, thisOutputArrayLength);
			*outputArrayLength = thisOutputArrayLength;
			return 1;
		}
		else {
			if (tlv_tag_isConstructed(thisTag) == true) {//if is Constructed go to childs

				if (1 == tlv_findTagFromThisUnsignedCharArrayAsTlv(outputArray,
					outputArrayLength,
					thisOutputArray +
					tlv_getLengthOfTagFromThisUnsignedCharArrayAsTlv(thisOutputArray) +
					tlv_getLengthOfLengthFromThisUnsignedCharArrayAsTlv(thisOutputArray),
					thisOutputArrayLength -
					tlv_getLengthOfTagFromThisUnsignedCharArrayAsTlv(thisOutputArray) -
					tlv_getLengthOfLengthFromThisUnsignedCharArrayAsTlv(thisOutputArray),
					searchedTag)) {
					return 1;
				}
			}
			else {//if is not constructed continue loop
				continue;
			}
		}

	}
	*outputArrayLength = 0;//return false//not found tag
	return 0;
}

bool tlv_tag_isConstructed(uint16_t  inputTag) {
	uint8_t firstByteOfTag = (uint8_t)((inputTag > 0x00FF) ? (inputTag >> 8) : (inputTag));
	if (((firstByteOfTag & 0xFF) & 0x20) != 0) {
		return true;
	}
	return false;
}
uint16_t  tlv_setTagLengthValueInUnsignedCharArrayAsTlv(uint8_t outputArray[], uint16_t* outputArrayLength, uint16_t  inputTag, uint8_t inputValue[], uint16_t  inputLength) {
	uint16_t  lengthOfOutput = 0;
    // tag
    if (inputTag > 0x00FF) {
        outputArray[lengthOfOutput++] = (uint8_t)(inputTag >> 8);
        outputArray[lengthOfOutput++] = (uint8_t)(inputTag & 0x00FF);
    } else {
        outputArray[lengthOfOutput++] = (uint8_t)inputTag;
    }
    // length
    if (inputLength < 0x0080) {
        outputArray[lengthOfOutput++] = (uint8_t)inputLength;
    } else if (inputLength < 0x0100) {
        outputArray[lengthOfOutput++] = 0x81;
        outputArray[lengthOfOutput++] = (uint8_t)inputLength;
    } else {
        outputArray[lengthOfOutput++] = 0x82;
        outputArray[lengthOfOutput++] = (uint8_t)(inputLength >> 8);
        outputArray[lengthOfOutput++] = (uint8_t)(inputLength & 0x00FF);
    }
    // value
    //memcpy(outputArray + lengthOfOutput, inputValue, inputLength);
    memmove(outputArray + lengthOfOutput, inputValue, inputLength);
    lengthOfOutput += inputLength;

    *outputArrayLength = lengthOfOutput;
    return lengthOfOutput;
}
void tlv_getTagLengthValueFromUnsignedCharArrayAsTlv(uint16_t* outputTag, uint8_t outputValue[], uint16_t* outputValueLength, uint8_t inputArray[], uint16_t  inputArrayLength) {
	*outputTag = tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(inputArray);
	tlv_getValueOfValueFromThisUnsignedCharArrayAsTlv(outputValue, outputValueLength, inputArray);
}
//===================================================================================================
uint8_t* tlv_unsignedCharArrayAsTlv_seekTagOnTlvWithoutChild(uint8_t outputArray[], int32_t* outputArrayLength, uint8_t inputArray[], uint16_t  inputArrayLength, uint16_t  searchTag) {
	uint8_t* pointerOfBytes;
	if (inputArray == NULL) {
		return NULL;
	}

	pointerOfBytes = inputArray;
	while (pointerOfBytes < inputArray + inputArrayLength) {
		if (tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(pointerOfBytes) == searchTag) {
			uint16_t  totalLength = tlv_getTotalLengthOfTlvFromThisUnsignedCharArrayAsTlv(pointerOfBytes);
			memmove(outputArray, pointerOfBytes, totalLength);
			*outputArrayLength = totalLength;
			return pointerOfBytes;
		}
		pointerOfBytes += tlv_getTotalLengthOfTlvFromThisUnsignedCharArrayAsTlv(pointerOfBytes);
	}
	return NULL;
}
//===================================================================================================
void tlv_reset(Tlv* thisTlv) {
	thisTlv->tag = 0;
	thisTlv->length = 0;
	memset(thisTlv->value, 0, sizeof(thisTlv->value));
	tlv_child_reset(thisTlv);
}
//main version
void tlv_child_reset_1(Tlv* thisTlv) {
	if (thisTlv) {
		int32_t i;
		switch (thisTlv->numberOfChild) {
		case 0:
			for (i = 0; i < TLV_MAXIMUM_LENGTH_OF_CHILD; i++) {
				thisTlv->child[i] = NULL;
			}
			break;
		default:
			for (i = 0; i < thisTlv->numberOfChild; i++) {
				(void)tlv_node_pool_free(thisTlv->child[i]);
				thisTlv->child[i] = NULL;
			}
			break;
		}
		thisTlv->numberOfChild = 0;
	}
}
//current version
void tlv_child_reset(Tlv* thisTlv) {
	if (thisTlv) {
		int32_t i = 0;
		bool mustBeFreeMemory = false;
		(thisTlv->numberOfChild > 0) ? (mustBeFreeMemory = true) : (mustBeFreeMemory = false);
		int32_t count = (mustBeFreeMemory ? thisTlv->numberOfChild : TLV_MAXIMUM_LENGTH_OF_CHILD);
//		debug_sendToPort(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, "tlv_child_reset() 1, ", "mustBeFreeMemory: %s", BOOL_ALPHA(mustBeFreeMemory));
//		debug_sendToPort(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, "tlv_child_reset() 2, ", "count: %d", count);
		for (i = 0; i < count; i++) {
			if (mustBeFreeMemory) { (void)tlv_node_pool_free(thisTlv->child[i]); }
			thisTlv->child[i] = NULL;
		}
		thisTlv->numberOfChild = 0;
	}
}
//current version that works
void tlv_child_reset_2(Tlv* thisTlv) {
	if (thisTlv) {
		int32_t i;
		for (i = 0; i < TLV_MAXIMUM_LENGTH_OF_CHILD; i++) {
//			debug_sendToPort(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, "tlv_child_reset() 1, ", "i: %d", i);
			thisTlv->child[i] = NULL;
		}
		thisTlv->numberOfChild = 0;
//		debug_sendToPort(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, "tlv_child_reset() 2", NULL);
	}
}
Tlv* tlv_new() {
	Tlv* tlv = (Tlv*)tlv_node_pool_malloc(sizeof(Tlv));
//	debug_sendToPort(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, "tlv_new() 1", NULL);
	if (!tlv) {
//		debug_sendToPort(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, "tlv_new() 2", NULL);
		return NULL;
	}
//	debug_sendToPort(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, "tlv_new() 3", NULL);
	tlv->numberOfChild = 0;
	tlv_reset(tlv);
	//tlv_child_reset(tlv);
//	debug_sendToPort(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, "tlv_new() 4", NULL);
	return tlv;
}
void tlv_delete(Tlv* thisTlv) {
//	debug_sendToPort(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, "tlv_delete() 1", NULL);
	if (thisTlv) {
//		debug_sendToPort(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, "tlv_delete() 2", NULL);
		tlv_reset(thisTlv);
//		debug_sendToPort(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, "tlv_delete() 3", NULL);
		(void)tlv_node_pool_free(thisTlv);
//		debug_sendToPort(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, "tlv_delete() 4", NULL);
	}
//	debug_sendToPort(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, "tlv_delete() 5", NULL);
}
uint8_t tlv_hasChild(Tlv* thisTlv) {
	if (thisTlv != NULL) {
		return tlv_tag_isConstructed(thisTlv->tag);
	}
	return 0;
}
void tlv_setTag(Tlv* thisTlv, uint16_t  tag) {
	if (thisTlv != NULL) {
		thisTlv->tag = tag;
	}
}
uint16_t tlv_getTag(Tlv* thisTlv) {
	if (thisTlv != NULL) {
		return thisTlv->tag;
	}
	return 0;
}
uint16_t tlv_getLength(Tlv* thisTlv) {
	if (thisTlv != NULL) {
		return thisTlv->length;
	}
	return 0;
}
void tlv_setLength(Tlv* thisTlv, uint16_t length) {
	if (thisTlv != NULL) {
		thisTlv->length = length;
	}
}
void tlv_setValue(Tlv* thisTlv, uint8_t inputValue[], uint16_t inputValueLength) {
	if (thisTlv != NULL) {
		memset(thisTlv->value, 0, TLV_MAXIMUM_LENGTH_OF_VALUE);
		memmove(thisTlv->value, inputValue, inputValueLength);
		tlv_setLength(thisTlv, inputValueLength);
	}
}
uint16_t tlv_getValue(Tlv* thisTlv, uint8_t outputValue[], uint16_t* outputValueLength) {
	if (thisTlv != NULL) {
		uint16_t  outputLength = tlv_getLength(thisTlv);
		memmove(outputValue, thisTlv->value, outputLength);
		*outputValueLength = outputLength;
		return outputLength;
	}
	return 0;
}
void tlv_setTlv(Tlv* thisTlv, uint16_t  inputTag, uint8_t inputValue[], uint16_t  inputValueLength) {
	if (thisTlv != NULL) {
		tlv_setTag(thisTlv, inputTag);
		tlv_setValue(thisTlv, inputValue, inputValueLength);
		tlv_child_reset(thisTlv);
	}
}
int32_t tlv_getNumberOfChild(Tlv* thisTlv) {
	if (thisTlv != NULL) {
		return thisTlv->numberOfChild;
	}
	return 0;
}
void tlv_child_setTlv(Tlv* thisTlv, uint16_t inputTag, uint8_t inputValue[], uint16_t inputValueLength) {
	if (thisTlv->numberOfChild < TLV_MAXIMUM_LENGTH_OF_CHILD) {
		if ((thisTlv->child[thisTlv->numberOfChild] = tlv_new()) != NULL) {
		
//#ifdef DEBUG_LEVEL_ON_TLV
//			int32_t i;
//			for (i = 0; i < inputValueLength; i++) {
//				communicationPort_usb_characterArray_sendElementAsHexaDecimal("inputValue[", i, "]: ", inputValue[i], ", ");
//			}			
//#endif

			memset(thisTlv->child[thisTlv->numberOfChild], 0, sizeof(Tlv));
			tlv_setTlv(thisTlv->child[thisTlv->numberOfChild], inputTag, inputValue, inputValueLength);
			thisTlv->numberOfChild++;
		}
	}
}
void tlv_child_delete(Tlv* thisTlv) {
//	debug_sendToPort(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, "tlv_child_delete() 1", NULL);
	if (thisTlv) {
//		debug_sendToPort(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, "tlv_child_delete() 2", NULL);
		int32_t i;
		for (i = 0; i < thisTlv->numberOfChild; i++) {
//			debug_sendToPort(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, "tlv_child_delete() 3", NULL);
			tlv_delete(thisTlv->child[i]);
//			debug_sendToPort(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, "tlv_child_delete() 4", NULL);
		}
//		debug_sendToPort(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, "tlv_child_delete() 5", NULL);
	}
}
//TODO: this version must be fixed
Tlv* tlvArray_new_1(int32_t length) {
	Tlv* tlvArray = (Tlv*)tlv_array_pool_malloc((size_t)length * sizeof(Tlv));
	if (!tlvArray) {
		return NULL;
	}
	tlvArray_reset(tlvArray, length);
	return tlvArray;
}
//the true version
Tlv* tlvArray_new(int32_t length) {
	Tlv* tlvArray = (Tlv*)tlv_array_pool_malloc((size_t)length * sizeof(Tlv));
	if (!tlvArray) {
		return NULL;
	}
	memset(tlvArray, 0, (length * sizeof(Tlv)));
	//tlvArray_reset(tlvArray, length);
	return tlvArray;
}
void tlvArray_delete(Tlv thisArray[], int32_t thisArrayLength) {
	tlvArray_reset(thisArray, thisArrayLength);
	(void)tlv_array_pool_free_ptr((void *)thisArray);
}
void tlvArray_reset(Tlv thisTlvArray[], int32_t thisTlvArrayLength) {
	if (thisTlvArray && thisTlvArrayLength > 0) {
		int32_t i;
		for (i = 0; i < thisTlvArrayLength; i++) {
			tlv_reset(&thisTlvArray[i]);
		}
	}
}
void tlv_convertUnsignedCharArrayAsTlvToPrimitiveTlv(Tlv* thisTlv, uint8_t inputArrayAsTlv[], uint16_t  inputArrayAsTlvLength) {
	tlv_reset(thisTlv);
	tlv_setTag(thisTlv, tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(inputArrayAsTlv));
	tlv_setValue(thisTlv,
		inputArrayAsTlv
		+ tlv_getLengthOfTagFromThisUnsignedCharArrayAsTlv(inputArrayAsTlv)
		+ tlv_getLengthOfLengthFromThisUnsignedCharArrayAsTlv(inputArrayAsTlv),
		tlv_getValueOfLengthFromThisUnsignedCharArrayAsTlv(inputArrayAsTlv));
}
int32_t tlv_parseUnsingedCharArrayAsTlvs(Tlv outputTlv[], int32_t* outputTlvLength, uint8_t inputArrayAsTlv[], int32_t inputArrayAsTlvLength) {
	int32_t tlvs = tlv_howManyTlvsIsExistInUnsignedCharArrayAsTlv(inputArrayAsTlv, inputArrayAsTlvLength);
	//debug_sendToPort(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, "tlv_parseUnsingedCharArrayAsTlvs() 2", NULL);
	int32_t i;
	for (i = 0; i < tlvs; i++) {
		uint8_t outputTlvArray[TLV_MAXIMUM_LENGTH_OF_VALUE] = { 0 };
		uint16_t outputTlvArrayLength = 0;
		//debug_sendToPort(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, "tlv_parseUnsingedCharArrayAsTlvs() 3", NULL);
		tlv_getIndexOfTlvInUnsignedCharArrayAsTlv(outputTlvArray, &outputTlvArrayLength, inputArrayAsTlv, inputArrayAsTlvLength, i);
		//debug_sendToPort(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, "tlv_parseUnsingedCharArrayAsTlvs() 4", NULL);
		{
			uint16_t tag = 0;
			uint8_t value[TLV_MAXIMUM_LENGTH_OF_VALUE] = { 0 };
			uint16_t valueLength = 0;
			tlv_getTagLengthValueFromUnsignedCharArrayAsTlv(&tag, value, &valueLength, outputTlvArray, outputTlvArrayLength);
			//debug_sendToPort(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, "tlv_parseUnsingedCharArrayAsTlvs() 5", NULL);
			tlv_setTlv(&outputTlv[i], tag, value, valueLength);
			//debug_sendToPort(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, "tlv_parseUnsingedCharArrayAsTlvs() 6", NULL);
		}
		if (tlv_hasChild(&outputTlv[i]) == true) {
			//debug_sendToPort(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, "tlv_parseUnsingedCharArrayAsTlvs() 7 tag ", "0x%02hX %s %s", tlv_getTag(&outputTlv[i]), "is constructed", "and must be parsed");
			tlv_child_parse(&outputTlv[i]);
		}
		else {
			//debug_sendToPort(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, "tlv_parseUnsingedCharArrayAsTlvs() 8 tag ", "0x%02hX %s", tlv_getTag(&outputTlv[i]), "is not constructed");
		}
	}
	*outputTlvLength = tlvs;
	//debug_sendToPort(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, "tlv_parseUnsingedCharArrayAsTlvs() 9 ", "tlvs: %d", tlvs);


	////this below function must be uncommented, because it do debug operation for total tlv and it is long, it has been uncommented
	//tlvArray_debug(outputTlv, tlvs);
	return tlvs;
}



void tlv_debug(bool debugLevel, const char* thisFile, const char* thisFunction, long thisLine, Tlv* thisTlv) {
	debug_sendToPort(debugLevel, thisFile, thisFunction, thisLine, "------------------------------------------------", NULL);
	debug_sendToPort(debugLevel, thisFile, thisFunction, thisLine, NULL, "{tag: %04X}", thisTlv->tag);
	debug_sendToPort(debugLevel, thisFile, thisFunction, thisLine, NULL, "{length: %04X}", thisTlv->length);
	//debug_uint8Array_sendToPort(debugLevel, thisFunction, thisFile, thisLine, "{value: ", thisTlv->value, thisTlv->length, "}");	
	if (debugLevel) debug_log_hex(LOG_LVL_DBG, LOG_MOD_TLV, thisFile, thisFunction, thisLine, "value", thisTlv->value, (size_t)thisTlv->length);
	debug_sendToPort(debugLevel, thisFile, thisFunction, thisLine, NULL, "{numberOfChild: %04X}", thisTlv->numberOfChild);
	int32_t i;
	for (i = 0; i < thisTlv->numberOfChild; i++) {
		debug_sendToPort(debugLevel, thisFile, thisFunction, thisLine, "[", NULL);
		tlv_debug(debugLevel, thisFile, thisFunction, thisLine, thisTlv->child[i]);
		debug_sendToPort(debugLevel, thisFile, thisFunction, thisLine, "]", NULL);
	}
	debug_sendToPort(debugLevel, thisFile, thisFunction, thisLine, "------------------------------------------------", NULL);
}
void tlvArray_debug(bool debugLevel, const char* thisFile, const char* thisFunction, long thisLine, Tlv tlv[], int32_t tlvLength) {
	if (tlv && tlvLength > 0) {
		int32_t i;
		for (i = 0; i < tlvLength; i++) {
			tlv_debug(debugLevel, thisFile, thisFunction, thisLine, &tlv[i]);
		}
	}
}
void tlv_child_parse(Tlv* thisTlv) {
	//debug_sendToPort(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, "tlv_child_parse() 1", NULL);
	int32_t childTlvs = tlv_howManyTlvsIsExistInUnsignedCharArrayAsTlv(thisTlv->value, thisTlv->length);
	//debug_sendToPort(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, "tlv_child_parse() 2, ", "childTlvs: %d", childTlvs);
	int32_t j;
	for (j = 0; j < childTlvs; j++) {
		//debug_sendToPort(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, "tlv_child_parse() 3, ", "j: %d", j);
		uint16_t childTag = 0;
		uint8_t childOutputTlvArray[TLV_MAXIMUM_LENGTH_OF_VALUE] = { 0 };
		uint16_t  childOutputTlvArrayLength = 0;
		tlv_getIndexOfTlvInUnsignedCharArrayAsTlv(childOutputTlvArray, &childOutputTlvArrayLength, thisTlv->value, thisTlv->length, j);
		//debug_uint8Array_sendToPort(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, "tlv_child_parse() 4 {", childOutputTlvArray, childOutputTlvArrayLength, "}");
		{
			uint16_t tag = 0;
			uint8_t value[TLV_MAXIMUM_LENGTH_OF_VALUE] = { 0 };
			uint16_t valueLength = 0;
			tlv_getTagLengthValueFromUnsignedCharArrayAsTlv(&tag, value, &valueLength, childOutputTlvArray, childOutputTlvArrayLength);
			tlv_child_setTlv(thisTlv, tag, value, valueLength);
			//tlv_debug(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, thisTlv);
		}
		if (tlv_hasChild(thisTlv->child[j]) == true) {
			//debug_sendToPort(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, "tlv_child_parse() 5, start of parsing child with ", "index: %d", j);
			tlv_child_parse(thisTlv->child[j]);
			//debug_sendToPort(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, "tlv_child_parse() 6, end of parsing child with ", "index: %d", j);
		}
	}
}
bool tlv_findTag(Tlv* thisTlv, Tlv* outputTlv, uint16_t  inputTag) {
	if (thisTlv != NULL) {
		//============================================================================================================
		tlv_reset(outputTlv);
		//============================================================================================================
		if (thisTlv->tag == inputTag) {
			tlv_setTag(outputTlv, thisTlv->tag);
			tlv_setValue(outputTlv, thisTlv->value, thisTlv->length);
			return true;
		}
		//============================================================================================================
		if (tlv_hasChild(thisTlv) == true) {
			int32_t j = 0;
			while (thisTlv->child[j] != NULL) {
				if (tlv_findTag(thisTlv->child[j], outputTlv, inputTag) == true) {
					return true;
				}
				j++;
			}
		}
		//============================================================================================================
		return false;
		//============================================================================================================
	}
	//============================================================================================================
	return false;
}
void tlv_findTagsListFromThisUnsignedCharArrayAsTlv(Tlv outputTlvs[], int32_t* outputTlvsLength, uint8_t inputTlvArray[], int32_t inputTlvArrayLength, uint16_t  inputTagsArray[], int32_t inputTagsArrayLength) {
	//debug_sendToPort(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, "tlv_findTagsListFromThisUnsignedCharArrayAsTlv() 1", NULL);
	int32_t numberOfoutputTlvs = 0;
	if (!inputTlvArray) {
		//debug_sendToPort(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, "tlv_findTagsListFromThisUnsignedCharArrayAsTlv() 2", NULL);
		*outputTlvsLength = 0;
		return;
	}
	//debug_sendToPort(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, "tlv_findTagsListFromThisUnsignedCharArrayAsTlv() 3", NULL);
	if (inputTlvArrayLength == 0) {
		//debug_sendToPort(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, "tlv_findTagsListFromThisUnsignedCharArrayAsTlv() 4", NULL);
		*outputTlvsLength = 0;
		return;
	}
	//debug_sendToPort(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, "tlv_findTagsListFromThisUnsignedCharArrayAsTlv() 5", NULL);
	//================================================================================================================
	if (!inputTagsArray) {
		//debug_sendToPort(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, "tlv_findTagsListFromThisUnsignedCharArrayAsTlv() 6", NULL);
		*outputTlvsLength = 0;
		return;
	}
	//debug_sendToPort(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, "tlv_findTagsListFromThisUnsignedCharArrayAsTlv() 7", NULL);
	if (inputTagsArrayLength == 0) {
		//debug_sendToPort(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, "tlv_findTagsListFromThisUnsignedCharArrayAsTlv() 8", NULL);
		*outputTlvsLength = 0;
		return;
	}
	//debug_sendToPort(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, "tlv_findTagsListFromThisUnsignedCharArrayAsTlv() 9", NULL);

	//================================================================================================================
	if (!outputTlvs) {
		//debug_sendToPort(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, "tlv_findTagsListFromThisUnsignedCharArrayAsTlv() 10", NULL);
		*outputTlvsLength = 0;
		return;
	}
	//================================================================================================================
#define TLV_ARRAY_MAXIMUM_LENGTH	100//const int32_t outputParsedTlvsMaximumLength = 100;
	//================================================================================================================
	Tlv* outputParsedTlvs = tlvArray_new(TLV_ARRAY_MAXIMUM_LENGTH);//Tlv outputParsedTlvs[TLV_ARRAY_MAXIMUM_LENGTH] = {0};
	//debug_sendToPort(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, "tlv_findTagsListFromThisUnsignedCharArrayAsTlv() 11", NULL);
	int32_t outputParsedTlvsLength = 0;
	if (!outputParsedTlvs) {
		//debug_sendToPort(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, "tlv_findTagsListFromThisUnsignedCharArrayAsTlv() 12", NULL);
		return;
	}
	else {
		//debug_sendToPort(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, "tlv_findTagsListFromThisUnsignedCharArrayAsTlv() 13", NULL);
		tlvArray_reset(outputParsedTlvs, TLV_ARRAY_MAXIMUM_LENGTH);
		//debug_sendToPort(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, "tlv_findTagsListFromThisUnsignedCharArrayAsTlv() 14", NULL);
		//============================================================================================================
		tlv_parseUnsingedCharArrayAsTlvs(outputParsedTlvs, &outputParsedTlvsLength, inputTlvArray, inputTlvArrayLength);
		//debug_sendToPort(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, "tlv_findTagsListFromThisUnsignedCharArrayAsTlv() 15", NULL);
		int32_t i;
		int32_t j;
		for (i = 0; i < outputParsedTlvsLength; i++) {
			for (j = 0; j < inputTagsArrayLength; j++) {
				Tlv foundTlv = { 0 };
				//debug_sendToPort(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, "tlv_findTagsListFromThisUnsignedCharArrayAsTlv() 16, ", "i: %d, j: %d", i, j);
				//debug_sendToPort(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, "tlv_findTagsListFromThisUnsignedCharArrayAsTlv() 17, ", "inputTagsArray[%d]: %hX", j, inputTagsArray[j]);
				switch (tlv_findTag(&outputParsedTlvs[i], &foundTlv, inputTagsArray[j])) {
				case true:
					//debug_sendToPort(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, "tlv_findTagsListFromThisUnsignedCharArrayAsTlv() 18, Found ", NULL);
					outputTlvs[numberOfoutputTlvs++] = foundTlv;//memcpy(&outputTlvs[numberOfoutputTlvs++], &foundTlv, sizeof(foundTlv));
					break;
				case false:
					//debug_sendToPort(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, "tlv_findTagsListFromThisUnsignedCharArrayAsTlv() 19, Not Found", NULL);
					break;
				}
			}
		}
		//============================================================================================================
		//free(outputParsedTlvs);
		
		tlvArray_delete(outputParsedTlvs, TLV_ARRAY_MAXIMUM_LENGTH);
		//debug_sendToPort(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, "tlv_findTagsListFromThisUnsignedCharArrayAsTlv() 20", NULL);
		*outputTlvsLength = numberOfoutputTlvs;
	}
	//debug_sendToPort(DEBUG_LEVEL_ON_TLV_VALUE, __FILE__, __LINE__, "tlv_findTagsListFromThisUnsignedCharArrayAsTlv() 21, ", "numberOfoutputTlvs: %d", numberOfoutputTlvs);
}
int8_t* tlv_convertToHexString(Tlv* thisTlv, int8_t* outputHexString) {
	//if (thisTlv != NULL) {
	//	//============================================================================================================
	//	int8_t hexString[2000 + 1] = { 0 };
	//	//============================================================================================================
	//	if (thisTlv->tag > 0xFF) {
	//		unsignedShort_convertToHexString(hexString + strlen(hexString), thisTlv->tag);
	//	}
	//	else {
	//		unsignedChar_convertToHexString(hexString + strlen(hexString), thisTlv->tag);
	//	}
	//	//============================================================================================================
	//	if (thisTlv->length > 0xFF) {
	//		unsignedShort_convertToHexString(hexString + strlen(hexString), thisTlv->length);
	//	}
	//	else {
	//		unsignedChar_convertToHexString(hexString + strlen(hexString), thisTlv->length);
	//	}
	//	//============================================================================================================
	//	unsignedCharArray_convertToHexString(hexString + strlen(hexString), thisTlv->value, thisTlv->length);
	//	//============================================================================================================
	//	strcpy(outputHexString, hexString);
	//	//============================================================================================================
	//	return outputHexString;
	//}
	//return NULL;
	if (thisTlv && outputHexString) {
		//============================================================================================================
		if (thisTlv->tag > 0xFF) {
			unsignedShort_convertToHexString(outputHexString + strlen(outputHexString), thisTlv->tag);
		}
		else {
			unsignedChar_convertToHexString(outputHexString + strlen(outputHexString), thisTlv->tag);
		}
		//============================================================================================================
		if (thisTlv->length > 0xFF) {
			unsignedShort_convertToHexString(outputHexString + strlen(outputHexString), thisTlv->length);
		}
		else {
			unsignedChar_convertToHexString(outputHexString + strlen(outputHexString), thisTlv->length);
		}
		//============================================================================================================
		unsignedCharArray_convertToHexString(outputHexString + strlen(outputHexString), thisTlv->value, thisTlv->length);
		//============================================================================================================
		return outputHexString;
	}
	return NULL;
}
bool tlv_getHexStringOfTagInThisUnsignedCharArrayAsTlv(int8_t* outputHexString, uint8_t inputArray[], int32_t inputArrayLength, uint16_t searchedTag) {
	Tlv outputTlv[20] = { 0 };
	int32_t outputTlvLength = 0;
	tlv_parseUnsingedCharArrayAsTlvs(outputTlv, &outputTlvLength, inputArray, inputArrayLength);
	int32_t i;
	for (i = 0; i < outputTlvLength; i++) {
		Tlv foundTlvByTag;
		tlv_reset(&foundTlvByTag);
		if (tlv_findTag(&outputTlv[i], &foundTlvByTag, searchedTag) == true) {
			tlv_convertToHexString(&foundTlvByTag, outputHexString);
			return true;
		}
		tlv_convertToHexString(&foundTlvByTag, outputHexString);
	}
	return false;
}
int32_t tlvArray_findFirstElementByTag(Tlv* outputTlv, Tlv thisTlvArray[], int32_t thisTlvArrayLength, uint16_t  searchTag) {
	int32_t i;
	for (i = 0; i < thisTlvArrayLength; i++) {
		if (tlv_getTag(&thisTlvArray[i]) == searchTag) {
			memmove(outputTlv, &thisTlvArray[i], sizeof(Tlv));
			//f = outputTlvs[i];
			return i;
		}
	}
	return -1;
}
int32_t tlvArray_findLastElementByTag(Tlv* outputTlv, Tlv thisTlvArray[], int32_t thisTlvArrayLength, uint16_t searchTag) {
	int32_t i;
	for (i = thisTlvArrayLength; i >= 0; i--) {
		//if (thisTlvArray[i].tag == searchTag) {
		if (tlv_getTag(&thisTlvArray[i]) == searchTag) {
			memmove(outputTlv, &thisTlvArray[i], sizeof(Tlv));
			//f = outputTlvs[i];
			return i;
		}
	}
	return -1;
}
bool tlv_equals(Tlv* thisTlv, Tlv* tlv) {
	if (thisTlv == NULL && tlv == NULL) {
		return true;//true
	}
	//==================================================
	if (thisTlv == NULL || tlv == NULL) {
		return false;//false
	}
	//==================================================
	if (thisTlv == tlv) {
		return true;//true
	}
	//==================================================
	return (memcmp(thisTlv, tlv, sizeof(*thisTlv)) == 0) ? 1 : 0;
}
//=====================================================================================================================
int32_t tlv_howManyTlsIsExistInUnsignedCharArrayAsTl(uint8_t inputArray[], int32_t inputArrayLength) {
	int32_t i = 0;
	int32_t tlsNumber = 0;
	do {
		//valueOfTag = tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(inputArray + i);
		//valueOfLength = tlv_getValueOfLengthFromThisUnsignedCharArrayAsTlv(inputArray + i);
		//fprintf(stdout, "%hX %hX\n", valueOfTag, valueOfLength);

		i += tlv_getLengthOfTagFromThisUnsignedCharArrayAsTlv(inputArray + i) + tlv_getLengthOfLengthFromThisUnsignedCharArrayAsTlv(inputArray + i);
		tlsNumber++;
	} while (i < inputArrayLength);
	return tlsNumber;
}
uint16_t tlv_getTotalLengthOfTlInUnsignedCharArrayAsTl(uint8_t inputArray[]) {
	if (inputArray == NULL) {
		return 0;
	}
	return (uint16_t)
		(
			tlv_getLengthOfTagFromThisUnsignedCharArrayAsTlv(inputArray)
			+
			tlv_getLengthOfLengthFromThisUnsignedCharArrayAsTlv(inputArray)
			);
}
int64_t tlv_getIndexOfTlInUnsignedCharArrayAsTl(uint8_t outputTl[], uint16_t* outputTlLength, uint8_t inputArray[], int32_t inputArrayLength, int64_t index) {
	int32_t tls = tlv_howManyTlsIsExistInUnsignedCharArrayAsTl(inputArray, inputArrayLength);
	int32_t indexOfNextTlv = 0;
	uint16_t  thisTlvLength = 0;
	if (0 <= index && index < tls) {
		int32_t i;
		for (i = 0; i < index; i++) {
			thisTlvLength = tlv_getTotalLengthOfTlInUnsignedCharArrayAsTl(inputArray + indexOfNextTlv);
			indexOfNextTlv += thisTlvLength;
		}
		memmove(outputTl, inputArray + indexOfNextTlv, tlv_getTotalLengthOfTlInUnsignedCharArrayAsTl(inputArray + indexOfNextTlv));
		*outputTlLength = tlv_getTotalLengthOfTlInUnsignedCharArrayAsTl(inputArray + indexOfNextTlv);
		return index;
	}
	else {
		*outputTlLength = 0;
		return -1;
	}
}
void tlv_parseUnsingedCharArrayAsTls(Tlv outputTlvs[], int32_t* outputTlvsLength, uint8_t inputArrayAsTls[], int32_t inputArrayAsTlsLength) {
	int32_t temporary = 0;
	//================================================================================================================
	uint8_t outputArray[TLV_MAXIMUM_LENGTH_OF_VALUE] = { 0 };
	uint16_t  outputArrayLength = 0;
	while (tlv_getIndexOfTlInUnsignedCharArrayAsTl(outputArray, &outputArrayLength, inputArrayAsTls, inputArrayAsTlsLength, temporary) != -1) {
		tlv_reset(&outputTlvs[temporary]);
		tlv_setTag(&outputTlvs[temporary], tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(outputArray));
		tlv_setLength(&outputTlvs[temporary], tlv_getValueOfLengthFromThisUnsignedCharArrayAsTlv(outputArray));
		temporary++;
	}
	*outputTlvsLength = temporary;
}



//=====================================================================================================================
int32_t tlvArray_getValueFromUnsignedCharArrayAsTlv(Tlv thisTlvArray[], int32_t thisTlvArrayLength, uint8_t unsignedCharArrayAsTlv[], uint16_t  unsignedCharArrayAsTlvLength) {
	if (!thisTlvArray || !unsignedCharArrayAsTlv) {
		return 0;
	}
	int32_t i;
	for (i = 0; i < thisTlvArrayLength; i++) {
		if (tlv_getLength(&thisTlvArray[i]) == 0) {
			uint8_t temporary[512] = { 0 };
			uint16_t  temporaryLength = 0;
			if (tlv_findTagFromThisUnsignedCharArrayAsTlv(temporary, &temporaryLength, unsignedCharArrayAsTlv, unsignedCharArrayAsTlvLength, tlv_getTag(&thisTlvArray[i])) == true) {
				tlv_convertUnsignedCharArrayAsTlvToPrimitiveTlv(&thisTlvArray[i], temporary, temporaryLength);
			}
		}
	}
	return 1;
}







