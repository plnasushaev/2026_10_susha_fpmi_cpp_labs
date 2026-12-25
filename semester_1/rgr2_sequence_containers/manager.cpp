#include "manager.h"
#include <fstream>
#include <algorithm>
#include <iomanip>
#include <utility>

Track::Track(int id, std::string title, std::vector<std::string> artists, int duration)
    : id(id), title(std::move(title)), artists(std::move(artists)), duration(duration) {
}

bool Track::operator==(const Track& other) const {
    return id == other.id;
}

std::ostream& operator<<(std::ostream& os, const Track& track) {
    os << "[ID: " << track.id << "] ";
    for (size_t i = 0; i < track.artists.size(); ++i) {
        os << track.artists[i];
        if (i + 1 < track.artists.size()) {
            os << ", ";
        }
    }
    int mins = track.duration / 60;
    int secs = track.duration % 60;
    os << " - " << track.title << " (" << mins << ":" << std::setw(2) << std::setfill('0') << secs
       << ")";
    return os;
}

void MusicManager::SaveHistory() const {
    std::ofstream file("history.txt", std::ios::trunc);
    for (const auto& track : history) {
        file << track << "\n";
    }
}

void MusicManager::AddToHistory(const Track& track) {
    history.push_front(track);
    if (history.size() > max_hist) {
        history.pop_back();
    }
    unsaved++;
    if (unsaved >= save_step) {
        SaveHistory();
        unsaved = 0;
    }
}

MusicManager::MusicManager(size_t m, size_t k) : max_hist(m), save_step(k) {
}

void MusicManager::AddToPlaylist(std::string title, std::vector<std::string> artists,
                                 int duration) {
    playlist.push_back(Track(next_id++, std::move(title), std::move(artists), duration));
}

void MusicManager::PlayTrackNumber(size_t n) {
    if (n == 0 || n > playlist.size()) {
        std::cout << "Invalid track number\n";
        return;
    }
    cur_idx = static_cast<int>(n - 1);
    PlayNextStep();
}

void MusicManager::SkipTracks(int offset) {
    if (playlist.empty())
        return;
    cur_idx += offset;
    if (cur_idx < 0)
        cur_idx = 0;
    if (cur_idx >= static_cast<int>(playlist.size())) {
        cur_idx = static_cast<int>(playlist.size()) - 1;
    }
    PlayNextStep();
}

void MusicManager::SwapTracks(size_t n1, size_t n2) {
    if (n1 == 0 || n1 > playlist.size() || n2 == 0 || n2 > playlist.size()) {
        std::cout << "Invalid track numbers\n";
        return;
    }
    std::swap(playlist[n1 - 1], playlist[n2 - 1]);
}

void MusicManager::PlayNext(std::string title, std::vector<std::string> artists, int duration) {
    queue.push_front(Track(next_id++, std::move(title), std::move(artists), duration));
}

void MusicManager::AddToQueue(std::string title, std::vector<std::string> artists, int duration) {
    queue.push_back(Track(next_id++, std::move(title), std::move(artists), duration));
}

void MusicManager::PlayNextStep() {
    if (!queue.empty()) {
        Track cur = queue.front();
        queue.pop_front();
        std::cout << "Playing (queue): " << cur << "\n";
        AddToHistory(cur);
        return;
    }
    if (cur_idx < static_cast<int>(playlist.size())) {
        Track cur = playlist[cur_idx];
        std::cout << "Playing (playlist): " << cur << "\n";
        AddToHistory(cur);
        cur_idx++;
    } else {
        std::cout << "Playlist ended\n";
    }
}

void MusicManager::RemoveFromHistory(int track_id) {
    size_t old_size = history.size();
    history.remove_if([track_id](const Track& t) { return t.id == track_id; });
    if (history.size() < old_size) {
        SaveHistory();
    }
}

void MusicManager::PrintStatus() const {
    std::cout << "\n================ PLAYER STATUS ================\n";
    std::cout << "1. Main playlist: \n";
    for (size_t i = 0; i < playlist.size(); ++i) {
        std::cout << "   " << (i + 1) << ". " << playlist[i]
                  << (static_cast<int>(i) == cur_idx ? "  <-- [NEXT]" : "") << "\n";
    }
    std::cout << "\n2. Queue (" << queue.size() << "):\n";
    if (queue.empty()) {
        std::cout << "(empty)\n";
    } else {
        for (const auto& t : queue) {
            std::cout << t << "\n";
        }
    }
    std::cout << "\n3. Listening history (limit - " << max_hist << "):\n";
    if (history.empty()) {
        std::cout << "(empty)\n";
    } else {
        for (const auto& t : history) {
            std::cout << t << "\n";
        }
    }
    std::cout << "===============================================\n\n";
}