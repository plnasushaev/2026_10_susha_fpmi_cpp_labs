#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <deque>
#include <list>

struct Track {
    int id;
    std::string title;
    std::vector<std::string> artists;
    int duration;

    Track(int id, std::string title, std::vector<std::string> artists, int duration);
    bool operator==(const Track& other) const;
};

std::ostream& operator<<(std::ostream& os, const Track& track);

class MusicManager {
private:
    std::vector<Track> playlist;
    int cur_idx = 0;
    int next_id = 1;
    std::deque<Track> queue;
    std::list<Track> history;
    size_t max_hist;
    size_t save_step;
    size_t unsaved = 0;

    void SaveHistory() const;
    void AddToHistory(const Track& track);

public:
    MusicManager(size_t m, size_t k);
    void AddToPlaylist(std::string title, std::vector<std::string> artists, int duration);
    void PlayTrackNumber(size_t n);
    void SkipTracks(int offset);
    void SwapTracks(size_t n1, size_t n2);
    void PlayNext(std::string title, std::vector<std::string> artists, int duration);
    void AddToQueue(std::string title, std::vector<std::string> artists, int duration);
    void PlayNextStep();
    void RemoveFromHistory(int track_id);
    void PrintStatus() const;
};