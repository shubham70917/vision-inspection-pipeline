#include "postprocessing/PostProcessor.hpp"
#include <algorithm>

namespace vip {
PostProcessor::PostProcessor(float conf) : m_conf(conf) {}

std::vector<Defect> PostProcessor::detect(const cv::Mat& processed) {
    std::vector<Defect> defects;
    if (processed.empty()) return defects;

    // Fixed-view prototype for this sample: a white cap is expected near the
    // upper center of the image. This is a heuristic, not a validated detector.
    const int x = static_cast<int>(processed.cols * 0.34);
    const int y = static_cast<int>(processed.rows * 0.16);
    const int w = static_cast<int>(processed.cols * 0.28);
    const int h = static_cast<int>(processed.rows * 0.20);
    const cv::Rect capSearch(x, y, w, h);
    cv::Mat bright;
    cv::threshold(processed(capSearch), bright, 190, 255, cv::THRESH_BINARY);
    const double brightFraction = cv::countNonZero(bright) / static_cast<double>(capSearch.area());
    // The supplied fixed-view video has a bright cap occupying this smaller
    // region; using the full upper image includes background and causes false alerts.
    const bool capLikelyPresent = brightFraction >= 0.08;
    if (!capLikelyPresent) {
        Defect d;
        d.bbox = capSearch;
        d.confidence = 0.90f; // heuristic score, not a calibrated probability
        d.label = "missing_cap_review";
        defects.push_back(d);
    }
    return defects;
}

void PostProcessor::draw(cv::Mat& frame, const std::vector<Defect>& defects, const cv::Size& analysisSize) {
    const double sx = static_cast<double>(frame.cols) / analysisSize.width;
    const double sy = static_cast<double>(frame.rows) / analysisSize.height;
    for (const auto& d : defects) {
        cv::Rect box(static_cast<int>(d.bbox.x * sx), static_cast<int>(d.bbox.y * sy),
                     static_cast<int>(d.bbox.width * sx), static_cast<int>(d.bbox.height * sy));
        cv::rectangle(frame, box, cv::Scalar(0,0,255), 2);
        std::string txt = d.label + " " + std::to_string(int(d.confidence*100)) + "%";
        cv::putText(frame, txt, cv::Point(box.x, std::max(15, box.y-5)),
                    cv::FONT_HERSHEY_SIMPLEX, 0.5, cv::Scalar(0,0,255), 1);
    }
}
} // namespace vip

