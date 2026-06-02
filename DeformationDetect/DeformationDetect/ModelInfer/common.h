#ifndef TRT_COMMON_H
#define TRT_COMMON_H

#include <iostream>

// Logger for TensorRT info/warning/errors
class Logger1 : public nvinfer1::ILogger
{
public:

    Logger1(): Logger1(Severity::kWARNING) {}

    Logger1(Severity severity): reportableSeverity(severity) {}

    void log(Severity severity, const char* msg) noexcept
    {
        // suppress messages with severity enum value greater than the reportable
        if (severity > reportableSeverity) return;

        switch (severity)
        {
        case Severity::kINTERNAL_ERROR: std::cerr << "INTERNAL_ERROR: "; break;
        case Severity::kERROR: std::cerr << "ERROR: "; break;
        case Severity::kWARNING: std::cerr << "WARNING: "; break;
        case Severity::kINFO: std::cerr << "INFO: "; break;
        default: std::cerr << "UNKNOWN: "; break;
        }
        std::cerr << msg << std::endl;
    }

    Severity reportableSeverity{Severity::kWARNING};
};

#endif