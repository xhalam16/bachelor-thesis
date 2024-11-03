#pragma once

enum class PreprocessingState
{
    IN_STRING,
    IN_SINGLE_LINE_COMMENT,
    IN_MULTI_LINE_COMMENT,
    LOADING_CODE,

    INITIAL
};
